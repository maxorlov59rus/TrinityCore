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
#include "AreaTriggerTemplate.h"
#include "AreaTrigger.h"
#include "SpellHistory.h"
#include "AreaTriggerAI.h"
#include "SpellScript.h"
#include "the_arcway.h"
#include "G3D/Vector3.h"

enum Spells
{
    // General Xakal
    SPELL_FEL_FISSURE           = 197776,
    SPELL_FEL_FISSURE_SUMMON    = 197765,
    SPELL_FEL_FISSURE_RUNE      = 197542,
    SPELL_FEL_FISSURE_SPIKE     = 197573,
    SPELL_FEL_ERUPTION          = 197579,
    SPELL_WICKED_SLAM           = 197810,
    SPELL_SHADOW_SLASH          = 212030,
    SPELL_SHADOW_SLASH_DMG      = 212071,
    SPELL_WAKE_OF_SHADOW        = 220441,
    SPELL_WAKE_OF_SHADOW_DMG    = 220443,
    SPELL_SHATTER               = 197814,

    // Dread Felbat
    SPELL_BOMBARDMENT_MISSILE   = 197787,
    SPELL_BOMBARDMENT_AURA      = 197786,
    SPELL_THIRST_BLOOD          = 220533,
};

enum Events
{
    EVENT_FEL_FISSURE   = 1,
    EVENT_WICKED_SLAM   = 2,
    EVENT_SHADOW_SLASH  = 3,
    EVENT_CALL_BATS     = 4,
    EVENT_RESTORE_STATE = 5,
    EVENT_BOMBARDMENT   = 6,

    EVENT_THIRST_BLOOD  = 7,
};

enum Adds
{
    NPC_FISSURE         = 100342,
    NPC_DREAD_FELBAT    = 100393,
};

enum Says
{
    SAY_INTRO       = 0,
    SAY_AGGRO       = 1,
    SAY_FEL_FISSURE = 2,
    SAY_SHADOW_SLASH= 3,
    SAY_FEL_BATS    = 4,
    SAY_KILL        = 5,
    SAY_WIPE        = 6,
    SAY_DEAD        = 7,
};

enum Actions
{
    ACTION_RUNE_ACTIVATED   = 1,
    ACTION_BAT_ATTACK       = 2,
};

const Position BatCenterPos = { 3319.334f, 4522.911f, 633.228f };

struct boss_general_xakal : public BossAI
{
    boss_general_xakal(Creature* creature) : BossAI(creature, DATA_GENERAL_XAKAL) { }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_FISSURE)
            summon->CastSpell(summon, SPELL_FEL_FISSURE_RUNE, true);
        else if (summon->GetEntry() == NPC_DREAD_FELBAT)
            summon->GetMotionMaster()->MoveRandom(25.f);

        BossAI::JustSummoned(summon);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        me->RemoveAllAreaTriggers();
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->RemoveAllAreaTriggers();
        Talk(SAY_DEAD);
        _JustDied();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim && victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustReachedHome() override
    {
        Talk(SAY_WIPE);
        _JustReachedHome();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_AGGRO);
        _JustEngagedWith(me);

        for (uint8 i = 0; i < 20; ++i)
            DoSummon(NPC_DREAD_FELBAT, BatCenterPos, 5s, TEMPSUMMON_CORPSE_TIMED_DESPAWN);

        events.ScheduleEvent(EVENT_FEL_FISSURE, 5s);
        events.ScheduleEvent(EVENT_WICKED_SLAM, 55s);
        events.ScheduleEvent(EVENT_SHADOW_SLASH, 13s);
        events.ScheduleEvent(EVENT_BOMBARDMENT, 10s);
        events.ScheduleEvent(EVENT_CALL_BATS, 30s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FEL_FISSURE:
            {
                Talk(SAY_FEL_FISSURE);
                DoCastAOE(SPELL_FEL_FISSURE);

                events.ScheduleEvent(EVENT_FEL_FISSURE, 11s);
                break;
            }

            case EVENT_WICKED_SLAM:
            {
                DoCast(SPELL_WICKED_SLAM);
                events.ScheduleEvent(EVENT_WICKED_SLAM, 30s);
                break;
            }

            case EVENT_SHADOW_SLASH:
            {
                Talk(SAY_SHADOW_SLASH);
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0, true))
                {
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    me->StopMoving();
                    DoCast(target, SPELL_SHADOW_SLASH);
                    events.ScheduleEvent(EVENT_RESTORE_STATE, 2s);
                }

                events.ScheduleEvent(EVENT_SHADOW_SLASH, 11s);
                break;
            }

            case EVENT_RESTORE_STATE:
            {
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            }

            case EVENT_BOMBARDMENT:
            {
                uint32 bats = urand(1, 2);
                uint8 activatedBats = 0;

                for (auto& it : summons)
                {
                    if (auto* bat = ObjectAccessor::GetCreature(*me, it))
                    {
                        if (bat->GetEntry() == NPC_DREAD_FELBAT)
                        {
                            bat->CastSpell(bat, SPELL_BOMBARDMENT_AURA, true);
                            activatedBats++;

                            if (activatedBats >= bats)
                                break;
                        }
                    }
                }

                events.ScheduleEvent(EVENT_CALL_BATS, 15s);
                break;
            }

            case EVENT_CALL_BATS:
            {
                Talk(SAY_FEL_BATS);
                uint8 activatedBats = 0;

                for (auto& it : summons)
                {
                    if (auto* bat = ObjectAccessor::GetCreature(*me, it))
                    {
                        if (bat->GetEntry() == NPC_DREAD_FELBAT)
                        {
                            bat->GetAI()->DoAction(ACTION_BAT_ATTACK);
                            activatedBats++;
                            if (activatedBats >= 2)
                                break;
                        }
                    }
                }
                events.ScheduleEvent(EVENT_CALL_BATS, 30s);
                break;
            }
        }
    }
};

struct npc_arc_fissure : public ScriptedAI
{
    npc_arc_fissure(Creature* creature) : ScriptedAI(creature)
    {
        _activated = false;
        _timerCheck = 0;
    }

    void CheckTargetNear()
    {
        bool hasPlayer = false;

        me->GetMap()->DoOnPlayers([this, &hasPlayer](Player* /*player*/)
        {
            hasPlayer = true;
        });

        if (hasPlayer)
        {
            DoCast(me, SPELL_FEL_ERUPTION, true);
            _timerCheck = 0;
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_RUNE_ACTIVATED)
            _activated = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_activated)
            return;

        _timerCheck += diff;

        if (_timerCheck >= 3500)
        {
            _timerCheck = 0;
            CheckTargetNear();
        }
    }

private:
    bool _activated;
    uint32 _timerCheck;
};

struct npc_arc_dread_felbat : public ScriptedAI
{
    npc_arc_dread_felbat(Creature* creature) : ScriptedAI(creature)
    {
        _isInLand = false;
        me->SetReactState(REACT_PASSIVE);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == CHASE_MOTION_TYPE && !_isInLand)
        {
            _isInLand = true;
            me->SetCanFly(false);
            me->SetDisableGravity(false);
            _events.ScheduleEvent(EVENT_THIRST_BLOOD, 10s);
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_BAT_ATTACK)
        {
            me->SetReactState(REACT_AGGRESSIVE);
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0, true))
                me->GetMotionMaster()->MoveChase(target);
        }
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
            if (eventId == EVENT_THIRST_BLOOD)
            {
                DoCastVictim(SPELL_THIRST_BLOOD);
                _events.ScheduleEvent(EVENT_THIRST_BLOOD, 15s);
            }
        }

        if (_isInLand)
            me->DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _isInLand;
};

//197786
class spell_arc_bombardment : public AuraScript
{
    PrepareAuraScript(spell_arc_bombardment);

    bool Load() override
    {
        _counter = 0;
        return true;
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        _counter++;

        if (_counter < 5)
            return;

        if (Unit* target = GetCaster()->GetAI()->SelectTarget(SelectTargetMethod::Random, 0, 0, true))
            GetCaster()->CastSpell(target, SPELL_BOMBARDMENT_MISSILE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_arc_bombardment::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }

private:
    uint8 _counter;
};

//197776
class spell_xakal_fel_fissure : public SpellScript
{
    PrepareSpellScript(spell_xakal_fel_fissure);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (!GetCaster() || !GetHitUnit())
            return;

        GetCaster()->CastSpell(GetHitUnit(), SPELL_FEL_FISSURE_SUMMON, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_xakal_fel_fissure::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

struct at_arc_fel_fissure : public AreaTriggerAI
{
    at_arc_fel_fissure(AreaTrigger* at) : AreaTriggerAI(at) { }

    void OnInitialize() override
    {
        _borned = false;
        _activated = false;
        _timerBorn = 0;
        _caster = at->GetCaster();
    }

    void OnUnitEnter(Unit* unit) override
    {
        if (!unit)
            return;

        if (unit->GetTypeId() != TYPEID_PLAYER)
            return;

        if (!_borned)
            return;

        if (!_activated)
        {
            _activated = true;
            if (Creature* caster = _caster ? _caster->ToCreature() : nullptr)
            {
                caster->CastSpell(caster, SPELL_FEL_FISSURE_SPIKE, true);
                caster->GetAI()->DoAction(ACTION_RUNE_ACTIVATED);
                caster->CastSpell(caster, SPELL_FEL_ERUPTION, true);
            }
            at->Remove();
        }
    }

    void OnUpdate(uint32 diff) override
    {
        if (_borned)
            return;

        _timerBorn += diff;

        if (_timerBorn >= 5 * IN_MILLISECONDS && !_borned)
            _borned = true;
    }

private:
    uint32 _timerBorn;
    bool _activated;
    bool _borned;
    Unit* _caster;
};

struct at_arc_wake_of_shadow : public AreaTriggerAI
{
    at_arc_wake_of_shadow(AreaTrigger* at) : AreaTriggerAI(at) { }

    void OnUnitEnter(Unit* unit) override
    {
        if (!unit)
            return;

        if (unit->GetTypeId() != TYPEID_PLAYER)
            return;

        unit->CastSpell(unit, SPELL_WAKE_OF_SHADOW_DMG, true);
    }

    void OnUnitExit(Unit* target, AreaTriggerExitReason /*reason*/) override
    {
        if (!target)
            return;

        if (target->GetTypeId() != TYPEID_PLAYER)
            return;

        target->RemoveAurasDueToSpell(SPELL_WAKE_OF_SHADOW_DMG);
    }
};

struct at_arc_shadow_slash : public AreaTriggerAI
{
    at_arc_shadow_slash(AreaTrigger* at) : AreaTriggerAI(at)
    {
        _timerWay = 0;
    }

    void SetupSpline()
    {
        if (!at->GetCaster())
            return;

        std::vector<G3D::Vector3> points;
        float dist = 100.f;

        G3D::Vector3 src = { at->GetPositionX(), at->GetPositionY(), at->GetPositionZ() };
        G3D::Vector3 tgt;

        tgt.x = src.x + (dist * cosf(at->GetOrientation()));
        tgt.y = src.y + (dist * sinf(at->GetOrientation()));
        tgt.z = src.z;

        float dx = (tgt.x - src.x);
        float dy = (tgt.y - src.y);

        for (uint32 i = 0; i < 100; ++i)
        {
            src.x += (dx/dist);
            src.y += (dy/dist);

            points.push_back(src);
        }

        at->InitSplines(points, at->GetDuration() * 0.8f);
    }

    void OnInitialize() override
    {
        SetupSpline();
    }

    void OnUpdate(uint32 diff) override
    {
        _timerWay += diff;

        if (_timerWay >= 1000)
        {
            _timerWay = 0;
            if (Unit* caster = at->GetCaster())
            {
                caster->GetSpellHistory()->ResetAllCooldowns();
                caster->CastSpell(Position(at->GetPositionX(), at->GetPositionY(), at->GetPositionZ()), SPELL_WAKE_OF_SHADOW, true);
            }
        }
    }

    void OnUnitEnter(Unit* unit) override
    {
        if (!unit)
            return;

        if (unit->GetTypeId() != TYPEID_PLAYER)
            return;

        if (Unit* caster = at->GetCaster())
            caster->CastSpell(unit, SPELL_SHADOW_SLASH_DMG, true);
    }

private:
    uint32 _timerWay;
};

void AddSC_boss_general_xakal()
{
    RegisterCreatureAI(boss_general_xakal);
    RegisterCreatureAI(npc_arc_fissure);
    RegisterCreatureAI(npc_arc_dread_felbat);
    RegisterAreaTriggerAI(at_arc_wake_of_shadow);
    RegisterAreaTriggerAI(at_arc_fel_fissure);
    RegisterAreaTriggerAI(at_arc_shadow_slash);
    RegisterSpellScript(spell_xakal_fel_fissure);
    RegisterSpellScript(spell_arc_bombardment);
}