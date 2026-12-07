/* This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "AreaTrigger.h"
#include "AreaTriggerTemplate.h"
#include "AreaTriggerAI.h"
#include "SpellScript.h"
#include "the_arcway.h"

enum Spells
{
    SPELL_CHRONO_SHARDS         = 203881,
    SPELL_SUMMON_CHRONO_SHARD   = 203254,
    SPELL_CHRONO_SHARD_PULSE    = 203835,
    SPELL_CHRONO_SHARD_SPAWN    = 203823,
    SPELL_ACCELERATING_BLAST    = 203176,
    SPELL_FORCE_BOMB            = 202974,
    SPELL_FORCE_BOMB_AREA       = 202975,
    SPELL_FORCE_DETONATION      = 203087,
    SPELL_FORCE_NOVA_AREA       = 203090,
    SPELL_FORCE_NOVA_DMG        = 203139,
    SPELL_TIME_SPLIT            = 203833,
    SPELL_BANISH_IN_TIME        = 203882,
    SPELL_BANISH_IN_TIME_AURA   = 203914, // Visual Effect on Screen
    SPELL_BANISH_IN_TIME_TELE   = 203883,
    SPELL_LOST_IN_TIME          = 203935,
    SPELL_UNSTABLE_MANA         = 220871,
    SPELL_UNSTABLE_MANA_DMG     = 220872,

    SPELL_TIME_LOCK             = 203957,
    SPELL_BREACH_DMG            = 203954,
};

enum Events
{
    EVENT_CHRONO_SHARDS         = 1,
    EVENT_ACCELERATING_BLAST    = 2,
    EVENT_FORCE_BOMB            = 3,
    EVENT_UNSTABLE_MANA         = 4,
    EVENT_BANISH_IN_TIME        = 5,

    EVENT_TIME_LOCK             = 6,
};

enum Says
{
    SAY_INTRO           = 0,
    SAY_INTRO_2         = 1,
    SAY_AGGRO           = 2,
    SAY_CHRONO          = 3,
    SAY_BANISH          = 4,
    SAY_REACH_SUCCESFUL = 5,
    SAY_KILL            = 6,
    SAY_WIPE            = 7,
    SAY_DEATH           = 8,
};

Position VandrosTeleportLocations [] =
{
    { 3144.530f, 4662.319f, 574.185f, 1.41f }, // Naltira Room
    { 3319.854f, 4522.469f, 570.788f, 1.53f }, // Xakal Room
    { 3155.316f, 5102.332f, 623.203f, 5.22f }, // Ivanyr Room
    { 3147.322f, 4887.054f, 617.710f, 0.20f }, // Corstilax Room
};

uint32 ROOM_POSITION = 0;
constexpr uint32 DATA_LOST_IN_TIME = 1;
constexpr uint32 LOST_IN_TIME_PHASE = 290;

struct boss_advisor_vandros : public BossAI
{
    boss_advisor_vandros(Creature* creature) : BossAI(creature, DATA_ADVISOR_VANDROS)
    {
        _lostInTime = false;
        _reachSuccesful = false;
    }

    uint32 GetData(uint32 id) const override
    {
        if (id == DATA_LOST_IN_TIME)
            return _reachSuccesful ? 0 : 1;

        return 0;
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim && victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustReachedHome() override
    {
        Talk(SAY_WIPE);
        me->SetReactState(REACT_AGGRESSIVE);
        _JustReachedHome();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->RemoveAllAreaTriggers();
        CreatureAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
        _JustDied();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
        _lostInTime = false;
        _reachSuccesful = false;
        events.ScheduleEvent(EVENT_FORCE_BOMB, 30s);
        events.ScheduleEvent(EVENT_CHRONO_SHARDS, 10s);
        events.ScheduleEvent(EVENT_ACCELERATING_BLAST, 3s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damagetype*/, SpellInfo const* /*spellInfo*/) override
    {
        if (me->HealthBelowPct(50) && !_lostInTime)
        {
            _lostInTime = true;
            _reachSuccesful = false;
            ROOM_POSITION = urand(0,3);
            events.DelayEvents(5000ms);
            events.ScheduleEvent(EVENT_BANISH_IN_TIME, 100ms);
        }
    }

    void SpellHit(WorldObject* /*who*/, SpellInfo const* spell) override
    {
        if (!spell)
            return;

        if (spell->HasEffect(SPELL_EFFECT_INTERRUPT_CAST) && me->HasAura(SPELL_BANISH_IN_TIME))
        {
            _reachSuccesful = true;
            Talk(SAY_REACH_SUCCESFUL);
            me->CastStop();
            me->SetReactState(REACT_AGGRESSIVE);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BANISH_IN_TIME_AURA);
            events.ScheduleEvent(EVENT_UNSTABLE_MANA, 15s);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BANISH_IN_TIME:
            {
                Talk(SAY_BANISH);
                me->CastSpell(me, SPELL_BANISH_IN_TIME, false);
                break;
            }

            case EVENT_ACCELERATING_BLAST:
            {
                DoCastVictim(SPELL_ACCELERATING_BLAST);
                events.ScheduleEvent(EVENT_ACCELERATING_BLAST, 7s);
                break;
            }

            case EVENT_CHRONO_SHARDS:
            {
                if (roll_chance(50))
                    Talk(SAY_CHRONO);

                for (uint32 i = 3; i > 0; --i)
                {
                    if (i % 2 == 0)
                        DoCast(me, SPELL_CHRONO_SHARDS, true);
                    else
                        DoCast(me, SPELL_SUMMON_CHRONO_SHARD, true);
                }

                events.ScheduleEvent(EVENT_CHRONO_SHARDS, 12s);
                break;
            }

            case EVENT_FORCE_BOMB:
            {
                DoCast(me, SPELL_FORCE_BOMB);
                events.ScheduleEvent(EVENT_FORCE_BOMB, 30s);
                break;
            }

            case EVENT_UNSTABLE_MANA:
            {
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0, true))
                    DoCast(target, SPELL_UNSTABLE_MANA);

                events.ScheduleEvent(EVENT_UNSTABLE_MANA, 40s);
                break;
            }

            default : break;
        }
    }

private:
    bool _lostInTime;
    bool _reachSuccesful;
};

struct npc_arc_chrono_shard : public ScriptedAI
{
    npc_arc_chrono_shard(Creature* creature) : ScriptedAI(creature)
    {
        me->CastSpell(me, SPELL_CHRONO_SHARD_SPAWN, true);
        _timerExplotion = 0;
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->CastSpell(me, SPELL_CHRONO_SHARD_PULSE, true);
        me->GetMotionMaster()->MovePoint(0, me->GetRandomNearPosition(25));
        _timerExplotion = 0;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == 0)
            me->AddUnitState(UNIT_STATE_ROOT);
    }

    void UpdateAI(uint32 diff) override
    {
        _timerExplotion += diff;

        if (_timerExplotion >= 8 * IN_MILLISECONDS)
        {
            _timerExplotion = 0;
            DoCast(me, SPELL_TIME_SPLIT, true);
            me->DespawnOrUnsummon(Milliseconds(4000));
        }
    }

private:
    uint32 _timerExplotion;
    bool _isCasted;
};

struct npc_arc_timeless_wraith : public ScriptedAI
{
    npc_arc_timeless_wraith(Creature* creature) : ScriptedAI(creature) { }

    EventMap _events;

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* victim) override
    {
        if (!victim)
            return;

        if (!victim->HasAura(SPELL_BANISH_IN_TIME_AURA))
            return;

        DoZoneInCombat();
        DoCast(victim, SPELL_TIME_LOCK);
        _events.ScheduleEvent(EVENT_TIME_LOCK, 2s);
    }

    bool CanAIAttack(Unit const* target) const override
    {
        if (!target)
            return false;

        if (!target->HasAura(SPELL_BANISH_IN_TIME_AURA))
            return false;

        return true;
    }

    void SpellHit(WorldObject* /*who*/, SpellInfo const* spell) override
    {
        if (!spell)
            return;

        if (spell->HasEffect(SPELL_EFFECT_INTERRUPT_CAST) && me->HasUnitState(UNIT_STATE_CASTING))
            _events.RescheduleEvent(EVENT_TIME_LOCK, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_TIME_LOCK)
            {
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0, true))
                    DoCast(target, SPELL_TIME_LOCK, false);

                _events.ScheduleEvent(EVENT_TIME_LOCK, 8s);
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

//202975
class spell_force_bomb : public SpellScript
{
    PrepareSpellScript(spell_force_bomb);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (!GetHitUnit())
            return;

        GetCaster()->CastSpell(GetHitUnit(), SPELL_FORCE_BOMB_AREA, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_force_bomb::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

//220871
class spell_vandros_unstable_mana : public AuraScript
{
    PrepareAuraScript(spell_vandros_unstable_mana);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (!GetUnitOwner())
            return;

        GetUnitOwner()->CastSpell(GetUnitOwner(), SPELL_UNSTABLE_MANA_DMG, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_vandros_unstable_mana::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

//203882
class spell_banish_in_time : public SpellScript
{
    PrepareSpellScript(spell_banish_in_time);

    void HandleBeforeCast()
    {
        if (!GetCaster())
            return;

        GetCaster()->GetMap()->DoOnPlayers([this](Player* player)
        {
            player->CastSpell(player, SPELL_BANISH_IN_TIME_AURA, true);
        });
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_banish_in_time::HandleBeforeCast);
    }
};

//203914
class spell_banish_in_time_aura : public AuraScript
{
    PrepareAuraScript(spell_banish_in_time_aura);

    void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetCaster()->GetAI()->GetData(DATA_LOST_IN_TIME) == 1)
        {
            InstanceScript* instance = GetCaster()->GetInstanceScript();

            if (instance)
                instance->DoCastSpellOnPlayers(SPELL_LOST_IN_TIME);
        }
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_banish_in_time_aura::HandleOnRemove, EFFECT_0, SPELL_AURA_AREA_TRIGGER, AURA_EFFECT_HANDLE_REAL);
    }
};

//203914
class spell_banish_in_time_buff : public AuraScript
{
    PrepareAuraScript(spell_banish_in_time_buff);

    void HandleOnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (!GetUnitOwner())
            return;

        GetUnitOwner()->CastSpell(GetUnitOwner(), SPELL_BANISH_IN_TIME_TELE, true);
    }

    void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_banish_in_time_buff::HandleOnApply, EFFECT_0, SPELL_AURA_SCREEN_EFFECT, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_banish_in_time_buff::HandleOnRemove, EFFECT_0, SPELL_AURA_SCREEN_EFFECT, AURA_EFFECT_HANDLE_REAL);
    }
};

//203883
class spell_banish_in_time_tele : public SpellScript
{
    PrepareSpellScript(spell_banish_in_time_tele);

    void HandleTeleport()
    {
        WorldLocation pos;
        pos.Relocate(VandrosTeleportLocations[ROOM_POSITION]);
        SetExplTargetDest(pos);
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_banish_in_time_tele::HandleTeleport);
    }
};

//203954
class spell_arc_breach : public AuraScript
{
    PrepareAuraScript(spell_arc_breach);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (!GetUnitOwner())
            return;

        GetUnitOwner()->CastSpell(GetUnitOwner(), SPELL_BREACH_DMG, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_arc_breach::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

struct at_arc_force_bomb : public AreaTriggerAI
{
    at_arc_force_bomb(AreaTrigger* at) : AreaTriggerAI(at)
    {
        _timerForce = 0;
    }

    void OnUpdate(uint32 diff) override
    {
        _timerForce += diff;

        if (_timerForce >= 4000)
        {
            _timerForce = 0;
            if (Unit* caster = at->GetCaster())
            {
                caster->CastSpell(Position(at->GetPositionX(), at->GetPositionY(), at->GetPositionZ()), SPELL_FORCE_NOVA_AREA, true);
                caster->CastSpell(Position(at->GetPositionX(), at->GetPositionY(), at->GetPositionZ()), SPELL_FORCE_DETONATION, true);
            }
        }
    }

private:
    uint32 _timerForce;
};

struct at_arc_force_nova : public AreaTriggerAI
{
    at_arc_force_nova(AreaTrigger* at) : AreaTriggerAI(at)
    {
        _timerForce = 0;
        _radius = 10.f;
    }

    void OnUpdate(uint32 diff) override
    {
        _timerForce += diff;

        if (_timerForce >= 500)
        {
            _timerForce = 0;

            at->GetMap()->DoOnPlayers([this](Player* player)
            {
                float dist = player->GetDistance2d(at);

                if (std::fabs(dist - _radius) <= 3.f)
                    OnUnitEnter(player);
                else
                    OnUnitExit(player, AreaTriggerExitReason::NotInside);
            });
            _radius += 4.f;
        }
    }

    void OnUnitEnter(Unit* target) override
    {
        if (target && target->GetTypeId() == TYPEID_PLAYER)
            target->CastSpell(target, SPELL_FORCE_NOVA_DMG, true);
    }

    void OnUnitExit(Unit* target, AreaTriggerExitReason /*reason*/) override
    {
        if (target && target->GetTypeId() == TYPEID_PLAYER)
            target->RemoveAurasDueToSpell(SPELL_FORCE_NOVA_DMG);
    }

private:
    uint32 _timerForce;
    float _radius;
};

void AddSC_boss_advisor_vandros()
{
    RegisterCreatureAI(boss_advisor_vandros);
    RegisterCreatureAI(npc_arc_chrono_shard);
    RegisterCreatureAI(npc_arc_timeless_wraith);
    RegisterAreaTriggerAI(at_arc_force_bomb);
    RegisterAreaTriggerAI(at_arc_force_nova);
    RegisterSpellScript(spell_force_bomb);
    RegisterSpellScript(spell_vandros_unstable_mana);
    RegisterSpellScript(spell_banish_in_time);
    RegisterSpellScript(spell_banish_in_time_aura);
    RegisterSpellScript(spell_banish_in_time_buff);
    RegisterSpellScript(spell_banish_in_time_tele);
    RegisterSpellScript(spell_arc_breach);
}