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

#include "Containers.h"
#include "CreatureAI.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SharedDefines.h"
#include "TemporarySummon.h"
#include "maw_of_souls.h"
#include <cmath>

enum Says
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_SUMMON                      = 2,
    SAY_FRAGMENT                    = 3,
    SAY_EMOTE_FRAGMENT              = 4,
    SAY_DEATH                       = 5,
}; 

enum Spells
{
    SPELL_COSMIC_SCYTHE             = 205330,
    SPELL_COSMIC_SCYTHE_VIS         = 198580,
    SPELL_COSMIC_SCYTHE_VIS_2       = 194667,
    SPELL_COSMIC_SCYTHE_DMG         = 194218,
    SPELL_SUM_SHACKLED_SERVITOR     = 194231,
    SPELL_FRAGMENT                  = 194325,

    //Heroic
    SPELL_NETHER_RIP_AURA           = 194668,

    //Summons
    SPELL_SHACKLED_SERVITOR         = 194259,
    SPELL_VOID_SNAP                 = 194266,
};

enum eEvents
{
    EVENT_COSMIC_SCYTHE             = 1,
    EVENT_SUM_SHACKLED_SERVITOR     = 2,
    EVENT_FRAGMENT                  = 3,
    EVENT_NETHER_RIP                = 4,
};

enum eMisc
{
    DATA_ACHIEVEMENT                = 0
};

// Local-only extension of the encounter types (not present in maw_of_souls.h)
enum eMawDataTypes
{
    DATA_SKJAL                      = 10, // TODO verify id, discrete value not colliding with 0,1,2
};

enum eActions
{
    ACTION_1                        = 1,
    ACTION_2                        = 2,
};

enum eNpcIds
{
    NPC_COSMIC_SCYTHE_2             = 100839, // TODO verify id
    NPC_SOUL_FRAGMENT               = 98761,  // TODO verify id
    NPC_CAPTURED_VALKYR             = 104906, // TODO verify id
};

enum eComponentEvents
{
    EVENT_1                         = 1,
    EVENT_2                         = 2,
    EVENT_3                         = 3,
    EVENT_4                         = 4,
    EVENT_5                         = 5,
    EVENT_6                         = 6,
};

//96754
struct boss_harbaron : public BossAI
{
    boss_harbaron(Creature* creature) : BossAI(creature, DATA_HARBARON) {}

    std::list<ObjectGuid> listGuid;
    std::list<ObjectGuid> trashGUID;
    bool _introDone = false;
    bool achievement = false;
    uint8 scytheRange = 0;

    void Reset() override
    {
        _Reset();
        achievement = true;
        trashGUID.clear();
    }

    void JustEngagedWith(Unit* who) override
    {
        Talk(SAY_AGGRO);
        _JustEngagedWith(who);
        me->SetReactState(REACT_AGGRESSIVE);

        events.RescheduleEvent(EVENT_COSMIC_SCYTHE, 4000ms);
        events.RescheduleEvent(EVENT_SUM_SHACKLED_SERVITOR, 7000ms);
        events.RescheduleEvent(EVENT_FRAGMENT, 18000ms);

        if (!IsNormal())
            events.RescheduleEvent(EVENT_NETHER_RIP, 13000ms);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        DespawnSouls();
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        DespawnSouls();
        _JustDied();

        if (auto skjal = instance->instance->GetCreature(instance->GetGuidData(DATA_SKJAL)))
            skjal->AI()->DoAction(ACTION_1);

        if (auto valkyra = me->FindNearestCreature(NPC_CAPTURED_VALKYR, 200.f, true))
            if (valkyra->IsAIEnabled())
                valkyra->AI()->DoAction(ACTION_2);

        if (CheckAura())
        {
            instance->DoCastSpellOnPlayers(213413);
            instance->DoRemoveAurasDueToSpellOnPlayers(213441);
        }
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == DATA_ACHIEVEMENT)
            return achievement;

        return 0;
    }

    void DoAction(int32 const action) override
    {
        if (action == ACTION_1)
            achievement = false;
    }

    bool CheckAura()
    {
        bool check = true;

        instance->instance->DoOnPlayers([&](Player* player)
        {
            if (!player->HasAura(213441))
                check = false;
        });

        return check;
    }

    void DespawnSouls()
    {
        for (auto const& guid : trashGUID)
            if (auto soul = ObjectAccessor::GetCreature(*me, guid))
                if (soul->IsInWorld())
                    soul->DespawnOrUnsummon();
    }

    void SpellHitTarget(WorldObject* target, const SpellInfo* spell) override
    {
        if (spell->Id == SPELL_COSMIC_SCYTHE)
        {
            float angle = me->GetRelativeAngle(target);
            scytheRange = 0.0f;

            for (uint8 i = 0; i < 6; ++i)
            {
                scytheRange += 5;
                Position pos = me->GetNearPosition(scytheRange, angle);
                scheduler.Schedule(Milliseconds(i * 100), [this, pos, angle](TaskContext const& /*task*/)
                {
                    me->SummonCreature(NPC_COSMIC_SCYTHE_2, pos, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, ObjectGuid::Empty);
                });
            }
        }

        if (spell->Id == SPELL_FRAGMENT)
        {
            uint8 maxCount = (IsMythic() || IsMythicPlus()) ? 4 : 2;
            float angle = frand(0.0f, 6.28f);

            for (uint8 i = 0; i < maxCount; ++i)
            {
                Position pos = target->GetFirstCollisionPosition(1.5f, angle);
                angle += 6.28f / maxCount;
                if (auto soul = target->SummonCreature(NPC_SOUL_FRAGMENT, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000ms))
                    trashGUID.push_back(soul->GetGUID());
            }
        }
    }

    void MoveInLineOfSight(Unit* who) override
    {  
        if (!who->IsPlayer())
            return;

        if (!_introDone && me->IsWithinDistInMap(who, 45.0f))
        {
            _introDone = true;
            Talk(SAY_INTRO);
        }
        BossAI::MoveInLineOfSight(who);
    }

    bool GetObjectData(ObjectGuid const& guid)
    {
        bool find = false;

        for (auto targetGuid : listGuid)
            if (targetGuid == guid)
                find = true;

        if (!find)
            listGuid.push_back(guid);

        return find;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_COSMIC_SCYTHE:
                    listGuid.clear();
                    me->AttackStop();
                    me->SetReactState(REACT_AGGRESSIVE);
                    scheduler.Schedule(2s, [this](TaskContext const& /*task*/)
                    {
                        me->SetReactState(REACT_PASSIVE);
                    });
                    DoCast(SPELL_COSMIC_SCYTHE);
                    events.RescheduleEvent(EVENT_COSMIC_SCYTHE, 8000ms);
                    break;
                case EVENT_SUM_SHACKLED_SERVITOR:
                {
                    Talk(SAY_SUMMON);
                    Position pos = me->GetFirstCollisionPosition(15.0f, frand(0.0f, 6.28f));
                    me->CastSpell(pos, SPELL_SUM_SHACKLED_SERVITOR, false);
                    events.RescheduleEvent(EVENT_SUM_SHACKLED_SERVITOR, 23000ms);
                    break;
                }
                case EVENT_FRAGMENT:
                    Talk(SAY_FRAGMENT);
                    if (auto pTarget = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                    {
                        Talk(SAY_EMOTE_FRAGMENT, pTarget);
                        DoCast(pTarget, SPELL_FRAGMENT);
                    }
                    events.RescheduleEvent(EVENT_FRAGMENT, 30000ms);
                    break;
                case EVENT_NETHER_RIP:
                    me->AddAura(SPELL_NETHER_RIP_AURA, me);
                    events.RescheduleEvent(EVENT_NETHER_RIP, 13000ms);
                    break;
            }
        }
        me->DoMeleeAttackIfReady();
    }
};

//100839
struct npc_harbaron_scythe : public ScriptedAI
{
    npc_harbaron_scythe(Creature* creature) : ScriptedAI(creature) 
    {
        me->SetReactState(REACT_PASSIVE);
    }

    EventMap events;

    void Reset() override
    {
        me->CastSpell(me, SPELL_COSMIC_SCYTHE_VIS, true);
        events.RescheduleEvent(EVENT_1, 2000ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_1:
                    me->RemoveAurasDueToSpell(SPELL_COSMIC_SCYTHE_VIS);
                    me->CastSpell(me, SPELL_COSMIC_SCYTHE_VIS_2, true);
                    me->CastSpell(Position(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() - 5.0f), SPELL_COSMIC_SCYTHE_DMG, true);
                    me->DespawnOrUnsummon(500ms);
                    break;
            }
        }
    }
};

//98693
struct npc_harbaron_shackled_servitor : public ScriptedAI
{
    npc_harbaron_shackled_servitor(Creature* creature) : ScriptedAI(creature) 
    {
        SetCombatMovement(false);
    }

    EventMap events;

    void Reset() override {}

    void IsSummonedBy(WorldObject* summoner) override
    {
        DoZoneInCombat();
        DoCastSelf(SPELL_SHACKLED_SERVITOR, CastSpellExtraArgs(TRIGGERED_FULL_MASK));
    }

    void JustEngagedWith(Unit* who) override
    {
        events.RescheduleEvent(EVENT_1, 2000ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_1:
                    DoCast(SPELL_VOID_SNAP);
                    events.RescheduleEvent(EVENT_1, 6000ms);
                    break;
            }
        }
    }
};

//98761
struct npc_harbaron_soul_fragment : public ScriptedAI
{
    npc_harbaron_soul_fragment(Creature* creature) : ScriptedAI(creature) 
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override {}

    void IsSummonedBy(WorldObject* summoner) override
    {
        summoner->CastSpell(me, 194345, true); //Clone Caster
        me->CastSpell(summoner, 194344, true); //Dmg tick summoner
        me->CastSpell(me, 194381, true); //Scale
        me->SetHomePosition(2933.75f, 683.98f, 553.48f, 0.0f);
        me->GetMotionMaster()->MoveRandom(10.0f);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (auto summoner = me->GetOwner())
        {
            if (auto aura = summoner->GetAura(194344, me->GetGUID()))
                aura->Remove();

            if (!summoner->HasAura(194344))
                summoner->RemoveAurasDueToSpell(194327);
        }
    }

    void UpdateAI(uint32 diff) override { }
};

//104906
struct npc_harbaron_captured_valkyr : public ScriptedAI
{
    npc_harbaron_captured_valkyr(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
    }

    uint32 timer = 0;

    void DoAction(int32 const action) override
    {
        if (action == ACTION_1)
            timer = 240000;

        if (action == ACTION_2)
        {
            timer = 0;
            Talk(2);
            me->DespawnOrUnsummon(5000ms);
        }
    }

    void Reset() override { }

    void UpdateAI(uint32 diff) override 
    {
        if (timer)
        {
            if (timer <= diff)
            {
                timer = 240000;

                Talk(1);
                if (auto boss = me->FindNearestCreature(BOSS_HARBARON, 250.f))
                    if (boss->IsAIEnabled())
                        boss->AI()->DoAction(ACTION_1);

                me->DespawnOrUnsummon(2000ms);
            }
            else
                timer -= diff;
        }
    }
};

//98919
struct npc_mos_seacursed_swiftblade : public ScriptedAI
{
    npc_mos_seacursed_swiftblade(Creature* creature) : ScriptedAI(creature) {}

    EventMap events;
    uint8 healtPct = 45;
    uint32 removeFlagsTimer = 0;

    void Reset() override
    {
        events.Reset();
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
    }

    void JustEngagedWith(Unit* who) override
    {
        events.RescheduleEvent(EVENT_1, Milliseconds(urandms(3, 4)));
        events.RescheduleEvent(EVENT_2, Milliseconds(urandms(7, 9)));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*dmgType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (HealthBelowPct(healtPct))
        {
            healtPct = 0;
            DoCast(194615);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (removeFlagsTimer)
        {
            if (removeFlagsTimer <= diff)
            {
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
            }
            else
                removeFlagsTimer -= diff;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_1:
                    DoCastVictim(199327);
                    events.RescheduleEvent(EVENT_1, Milliseconds(urandms(9, 11)));
                    break;
                case EVENT_2:
                {
                    me->AttackStop();
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                    me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
                    removeFlagsTimer = 4300;
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random))
                    {
                        DoCast(199250);
                        DoCast(185325);
                        me->CastSpell(target, 199232);
                    }
                    events.RescheduleEvent(EVENT_2, Milliseconds(urandms(17, 20)));
                    break;
                }
            }
        }
        me->DoMeleeAttackIfReady();
    }
};

//194668
class spell_harbaron_nether_rip : public AuraScript
{
    PrepareAuraScript(spell_harbaron_nether_rip);

    void PeriodicTick(AuraEffect const* aurEff)
    {
        if (!GetCaster())
            return;

        if (GetCaster()->GetMap()->IsMythic() || GetCaster()->GetMap()->IsMythicPlus())
            if (aurEff->GetTickNumber() == 1 || aurEff->GetTickNumber() == 3)
                return;

        if (aurEff->GetTickNumber() % 2)
        {
            Position pos = GetCaster()->GetRandomNearPosition(10.0f);
            GetCaster()->CastSpell(pos, 199457, true); //Hack. 198726
        }
        else
            GetCaster()->CastSpell(GetCaster(), 198724, true);
        //and else 198727?
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_harbaron_nether_rip::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

//194218
class spell_harbaron_cosmic_scythe_filter : public SpellScript
{
    PrepareSpellScript(spell_harbaron_cosmic_scythe_filter);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (!GetCaster())
            return;

        targets.remove_if([this](WorldObject* object) -> bool
        {
            if (object == nullptr)
                return true;

            if (Unit* owner = GetCaster()->GetOwner())
                if (boss_harbaron* ai = static_cast<boss_harbaron*>(owner->ToCreature()->GetAI()))
                    if (ai->GetObjectData(object->GetGUID()))
                        return true;

            return false;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_harbaron_cosmic_scythe_filter::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

//29683
class achievement_helheim_hath_no_fury : public AchievementCriteriaScript
{
public:
    achievement_helheim_hath_no_fury() : AchievementCriteriaScript("achievement_helheim_hath_no_fury") { }

    bool OnCheck(Player* /*player*/, Unit* target) override
    {
        if (!target)
            return false;

        if (auto boss = target->ToCreature())
            if (boss->GetMap()->IsMythic() || boss->GetMap()->IsMythicPlus())
                if (boss->GetAI()->GetData(DATA_ACHIEVEMENT))
                    return true;

        return false;
    }
};

void AddSC_boss_harbaron()
{
    RegisterCreatureAI(boss_harbaron);
    RegisterCreatureAI(npc_harbaron_scythe);
    RegisterCreatureAI(npc_harbaron_shackled_servitor);
    RegisterCreatureAI(npc_harbaron_soul_fragment);
    RegisterCreatureAI(npc_harbaron_captured_valkyr);
    RegisterCreatureAI(npc_mos_seacursed_swiftblade);
    RegisterSpellScript(spell_harbaron_nether_rip);
    RegisterSpellScript(spell_harbaron_cosmic_scythe_filter);
    new achievement_helheim_hath_no_fury();
}