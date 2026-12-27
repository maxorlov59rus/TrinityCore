/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */
// Parhelion Plaza — Gladius Slaurna (delve boss)
// Skeleton based on research; SpellId placeholders are filled after client session / 12.1 DBC dump.

#include "CellImpl.h"
#include "Creature.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

#include <algorithm>
#include <cmath>
#include <list>
#include <set>

namespace
{
    constexpr uint32 NPC_GLADIUS_SLAURNA       = 246621;
    constexpr uint32 NPC_SACRIFICIAL_VOIDCALLER = 252330;
    constexpr uint32 NPC_VALEERA_SANGUINAR      = 249057;

    // Confirmed on Wowhead/DB2 12.1.7:
    //   1251883 Void Bolt (2s cast, interruptible)
    //   1254856 Devouring Nova (5s cast, 100m, absorbs nearby demons)
    //   1254457 Voidscar Raze (40m instant dummy/server script)
    //   1254456 Voidscar Raze copy beam (charge/area trigger)
    //   1254455 Voidscar Raze hit (3s stun + periodic trigger)
    constexpr uint32 SPELL_VOID_BOLT       = 1251883;
    constexpr uint32 SPELL_VOIDSCAR_RAZE   = 1254457;
    constexpr uint32 SPELL_RAZE_COPY_BEAM  = 1254456;
    constexpr uint32 SPELL_RAZE_HIT        = 1254455;
    constexpr uint32 SPELL_DEVOURING_NOVA  = 1254856;
    constexpr uint32 SPELL_NOVA_KNOCKBACK  = 0; // knockback is in Devouring Nova
    constexpr uint32 SPELL_ABSORB_ADD_BUFF = 0; // buff is in Devouring Nova

    // Timings are guidelines; calibrate during smoke test.
    constexpr Milliseconds TIMER_FIRST_SUMMON  = 2s;
    constexpr Milliseconds TIMER_SUMMON_REPEAT = 30s;
    constexpr Milliseconds TIMER_FIRST_RAZE    = 6s;
    constexpr Milliseconds TIMER_RAZE_REPEAT   = 14s;
    constexpr Milliseconds TIMER_RAZE_COPY     = 2s;
    constexpr Milliseconds TIMER_FIRST_NOVA    = 20s;
    constexpr Milliseconds TIMER_NOVA_REPEAT   = 45s;
    constexpr Milliseconds TIMER_NOVA_FINISH   = 5s;

    constexpr float RAZE_BEAM_RANGE      = 40.0f;
    constexpr float RAZE_ABSORB_RADIUS   = 3.0f; // CLIENT-SESSION: уточнить по клиенту
    constexpr float NOVA_ADD_SEARCH_RANGE = 100.0f;

    float DistanceToSegment(WorldObject const* point, WorldObject const* a, WorldObject const* b)
    {
        float const ax = a->GetPositionX();
        float const ay = a->GetPositionY();
        float const az = a->GetPositionZ();
        float const bx = b->GetPositionX();
        float const by = b->GetPositionY();
        float const bz = b->GetPositionZ();
        float const px = point->GetPositionX();
        float const py = point->GetPositionY();
        float const pz = point->GetPositionZ();

        float const abx = bx - ax;
        float const aby = by - ay;
        float const abz = bz - az;
        float const apx = px - ax;
        float const apy = py - ay;
        float const apz = pz - az;

        float const abLenSq = abx * abx + aby * aby + abz * abz;
        float t = 0.0f;
        if (abLenSq > 0.0f)
            t = std::clamp((apx * abx + apy * aby + apz * abz) / abLenSq, 0.0f, 1.0f);

        float const dx = px - (ax + abx * t);
        float const dy = py - (ay + aby * t);
        float const dz = pz - (az + abz * t);
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }
}

enum GladiusEvents
{
    EVENT_SUMMON_VOIDCALLERS = 1,
    EVENT_VOIDSCAR_RAZE,
    EVENT_RAZE_COPY,
    EVENT_DEVOURING_NOVA,
    EVENT_NOVA_FINISH,
};

struct boss_gladius_slaurna : public ScriptedAI
{
    explicit boss_gladius_slaurna(Creature* creature)
        : ScriptedAI(creature), _damageStack(0) { }

    void Reset() override
    {
        _events.Reset();
        _damageStack = 0;
        _summonedAdds.clear();
        _seenAlivePlayers.clear();
        _summonStage = 0;
        _playerDied = false;
        _razeTargetGuid.Clear();
        me->RemoveAllAuras();
        me->SetReactState(REACT_DEFENSIVE);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _seenAlivePlayers.clear();
        _summonStage = 0;
        _playerDied = false;
        _razeTargetGuid.Clear();
        _events.ScheduleEvent(EVENT_VOIDSCAR_RAZE, TIMER_FIRST_RAZE);
        _events.ScheduleEvent(EVENT_SUMMON_VOIDCALLERS, TIMER_FIRST_SUMMON);
        _events.ScheduleEvent(EVENT_DEVOURING_NOVA, TIMER_FIRST_NOVA);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        _damageStack = 0;
        _summonedAdds.clear();
        _seenAlivePlayers.clear();
        _summonStage = 0;
        _playerDied = false;
        _razeTargetGuid.Clear();
    }

    void DoSummonVoidcallers()
    {
        static constexpr float summonOffsets[3][2] =
        {
            {  5.0f,  3.0f },
            { -5.0f,  3.0f },
            {  0.0f, -6.0f },
        };

        // Retail: three Sacrificial Voidcallers at the start and on every wave.
        uint32 const count = 3u;
        for (uint32 i = 0; i < count; ++i)
        {
            auto const& off = summonOffsets[i];
            Position pos = me->GetPosition();
            pos.m_positionX += off[0];
            pos.m_positionY += off[1];
            if (Creature* add = me->SummonCreature(NPC_SACRIFICIAL_VOIDCALLER, pos,
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 15s))
            {
                _summonedAdds.insert(add->GetGUID());
                if (Unit* victim = me->GetVictim())
                {
                    add->SetInCombatWith(victim);
                    add->AI()->AttackStart(victim);
                }
            }
        }
    }

    // Voidscar Raze targets the farthest unit. Valeera (companion, entry 249057)
    // is included as a candidate and wins ties, matching retail behavior where the
    // farthest target is normally Valeera even though she is not a Player.
    Unit* GetFarthestCompanionTarget(float maxRange) const
    {
        Unit* farthest = nullptr;
        float bestDistance = -1.0f;

        if (Creature* valeera = me->FindNearestCreature(NPC_VALEERA_SANGUINAR, maxRange, true))
        {
            if (valeera->IsAlive() && me->IsWithinDist(valeera, maxRange))
            {
                farthest = valeera;
                bestDistance = me->GetDistance(valeera);
            }
        }

        for (MapReference const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || !me->IsWithinDist(player, maxRange))
                continue;

            float const distance = me->GetDistance(player);
            if (distance > bestDistance)
            {
                bestDistance = distance;
                farthest = player;
            }
        }

        return farthest;
    }

    void ApplyRazeBeamCopy(Unit* target)
    {
        if (!target || !target->IsAlive())
            return;

        // The copy travels along the marked line and hits/knocks back everything in it.
        auto hitUnit = [this, target](Unit* unit)
        {
            if (!unit || !unit->IsAlive() || unit == me)
                return;
            if (DistanceToSegment(unit, me, target) > RAZE_ABSORB_RADIUS)
                return;

            me->CastSpell(unit, SPELL_RAZE_HIT, true);
            unit->KnockbackFrom(me->GetPosition(), 18.0f, 8.0f);
        };

        for (MapReference const& ref : me->GetMap()->GetPlayers())
        {
            if (Player* player = ref.GetSource())
                hitUnit(player);
        }

        if (Creature* valeera = me->FindNearestCreature(NPC_VALEERA_SANGUINAR, RAZE_BEAM_RANGE, true))
            hitUnit(valeera);

        if (SPELL_RAZE_COPY_BEAM)
            me->CastSpell(target, SPELL_RAZE_COPY_BEAM, true);

        AbsorbAddsOnPath(target);
    }

    void AbsorbAddsOnPath(Unit* target)
    {
        if (!target)
            return;

        std::list<Creature*> adds;
        me->GetCreatureListWithEntryInGrid(adds, NPC_SACRIFICIAL_VOIDCALLER, RAZE_BEAM_RANGE);

        for (Creature* add : adds)
        {
            if (!add || !add->IsAlive())
                continue;

            if (DistanceToSegment(add, me, target) > RAZE_ABSORB_RADIUS)
                continue;

            _summonedAdds.erase(add->GetGUID());
            add->DespawnOrUnsummon();
            ++_damageStack;
            if (SPELL_ABSORB_ADD_BUFF)
                DoCastSelf(SPELL_ABSORB_ADD_BUFF);
        }
    }

    void HandleNovaFinish()
    {
        std::list<Creature*> adds;
        me->GetCreatureListWithEntryInGrid(adds, NPC_SACRIFICIAL_VOIDCALLER, NOVA_ADD_SEARCH_RANGE);

        uint32 consumed = 0;
        for (Creature* add : adds)
        {
            if (!add || !add->IsAlive())
                continue;

            _summonedAdds.erase(add->GetGUID());


            add->KillSelf(false);
            ++consumed;
        }

        if (!consumed)
            return;

        _damageStack += consumed;
        if (SPELL_ABSORB_ADD_BUFF)
        {
            for (uint32 i = 0; i < consumed; ++i)
                DoCastSelf(SPELL_ABSORB_ADD_BUFF);
        }
    }

    void RefreshPlayerDeathFlag()
    {
        for (MapReference const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player)
                continue;
            ObjectGuid const guid = player->GetGUID();
            if (player->IsAlive())
                _seenAlivePlayers.insert(guid);
            else if (_seenAlivePlayers.count(guid))
            {
                _playerDied = true;
                _summonStage = 3;
            }
        }
    }

    void UpdateAI(uint32 diff) override
    {
        RefreshPlayerDeathFlag();
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SUMMON_VOIDCALLERS:
                    DoSummonVoidcallers();
                    _events.ScheduleEvent(EVENT_SUMMON_VOIDCALLERS, TIMER_SUMMON_REPEAT);
                    break;

                case EVENT_VOIDSCAR_RAZE:
                    if (SPELL_VOIDSCAR_RAZE)
                    {
                        if (Unit* target = GetFarthestCompanionTarget(RAZE_BEAM_RANGE))
                        {
                            _razeTargetGuid = target->GetGUID();
                            DoCast(target, SPELL_VOIDSCAR_RAZE);
                            _events.ScheduleEvent(EVENT_RAZE_COPY, TIMER_RAZE_COPY);
                        }
                    }
                    _events.ScheduleEvent(EVENT_VOIDSCAR_RAZE, TIMER_RAZE_REPEAT);
                    break;

                case EVENT_RAZE_COPY:
                    if (Unit* target = ObjectAccessor::GetUnit(*me, _razeTargetGuid))
                        ApplyRazeBeamCopy(target);
                    _razeTargetGuid.Clear();
                    break;

                case EVENT_DEVOURING_NOVA:
                    if (SPELL_DEVOURING_NOVA)
                    {
                        DoCastSelf(SPELL_DEVOURING_NOVA);
                        _events.ScheduleEvent(EVENT_NOVA_FINISH, TIMER_NOVA_FINISH);
                    }
                    _events.ScheduleEvent(EVENT_DEVOURING_NOVA, TIMER_NOVA_REPEAT);
                    break;

                case EVENT_NOVA_FINISH:
                    HandleNovaFinish();
                    break;

                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    std::set<ObjectGuid> _summonedAdds;
    std::set<ObjectGuid> _seenAlivePlayers;
    uint32 _summonStage = 0;
    bool _playerDied = false;
    uint32 _damageStack;
    ObjectGuid _razeTargetGuid;
};

enum VoidcallerEvents
{
    EVENT_VOIDCALLER_VOID_BOLT = 1,
};

struct npc_sacrificial_voidcaller : public ScriptedAI
{
    explicit npc_sacrificial_voidcaller(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _events.ScheduleEvent(EVENT_VOIDCALLER_VOID_BOLT, 2s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.Reset();
        _events.ScheduleEvent(EVENT_VOIDCALLER_VOID_BOLT, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_VOIDCALLER_VOID_BOLT)
            {
                DoCastVictim(SPELL_VOID_BOLT);
                _events.Repeat(3500ms);
            }
        }

        me->DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

void AddSC_boss_gladius_slaurna()
{
    RegisterCreatureAI(boss_gladius_slaurna);
    RegisterCreatureAI(npc_sacrificial_voidcaller);
}