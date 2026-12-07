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
#include "the_arcway.h"
#include "AreaTrigger.h"
#include "SpellHistory.h"
#include "AreaTriggerAI.h"
#include "Vehicle.h"
#include "SpellScript.h"


enum Spells
{
    // Naltira
    SPELL_BLINK_STRIKES             = 199810,
    SPELL_BLINK_STRIKES_DMG         = 199811,
    SPELL_NETHER_VENOM_AOE          = 199956,
    SPELL_NETHER_VENOM              = 200024,
    SPELL_NETHER_VENOM_AREA         = 200036,
    SPELL_NETHER_VENOM_DMG          = 200040,
    SPELL_TANGLED_WEB               = 200227,
    SPELL_TANGLED_WEB_BEAM          = 200237,
    SPELL_TANGLED_WEB_JUMP          = 200230,
    SPELL_TANGLED_WEB_DMG           = 200284,
    SPELL_TANGLED_WEB_VISUAL_AOE    = 200288,

    // Vicious Manafang
    SPELL_DEVOUR                    = 224425,
    SPELL_DEVOUR_DMG                = 211543,
    SPELL_ARCANE_WEB_BEAM           = 209834,

};

enum Events
{
    // Naltira
    EVENT_MANAFANG              = 1,
    EVENT_BLINK_STRIKES         = 2,
    EVENT_SECOND_BLINK          = 3,
    EVENT_NETHER_VENOM          = 4,
    EVENT_TANGLED_WEB           = 5,
    EVENT_BLINK_STRIKES_TANK    = 6,
    EVENT_BLINK_STRIKES_END     = 7,

    // Vicious Manafang
    EVENT_DEVOUR                = 8,
};

enum Adds
{
    NPC_VICIOUS_MANAFANG = 110966,
    NPC_SLC_GENERIC_MOP  = 68553,
};

enum Data
{
    DATA_TANGLED_WEB_TARGET_1 = 1,
    DATA_TANGLED_WEB_TARGET_2 = 2,
    DATA_SPIDER_BEAM          = 3,
    DATA_TRAPPED_PLAYER       = 4,
    DATA_BLINK_STRIKES        = 5,
};

enum Actions
{
    ACTION_TELEPORT_TANK    = 1,
    ACTION_ACTIVATE_SPIDER  = 2,
    ACTION_CAST_DEVOUR      = 3,
};


using CreatureList = std::list<Creature*>;

struct boss_naltira : public BossAI
{
    boss_naltira(Creature* creature) : BossAI(creature, DATA_NALTIRA) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith(me);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        SummonSpiders();
        events.ScheduleEvent(EVENT_MANAFANG, 30s);
        events.ScheduleEvent(EVENT_BLINK_STRIKES, 15s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void SummonSpiders()
    {
        CreatureList dummys;

        me->GetCreatureListWithEntryInGrid(dummys, NPC_SLC_GENERIC_MOP);

        for (auto& it : dummys)
        {
            Position pos = it->GetPosition();
            pos.m_positionZ -= 5.f;
            auto* spider = DoSummon(NPC_VICIOUS_MANAFANG, pos, 10s, TEMPSUMMON_CORPSE_DESPAWN);

            if (spider)
            {
                spider->CastSpell(it, SPELL_ARCANE_WEB_BEAM, true);
                spider->GetAI()->SetGUID(it->GetGUID(), DATA_SPIDER_BEAM);
            }
        }
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id == DATA_TANGLED_WEB_TARGET_1)
            _targetOneGuid = guid;
        else if (id == DATA_TANGLED_WEB_TARGET_2)
            _targetTwoGuid = guid;
    }

    ObjectGuid GetGUID(int32 id) const override
    {
        if (id == DATA_TANGLED_WEB_TARGET_1)
            return _targetOneGuid;
        else if (id == DATA_TANGLED_WEB_TARGET_2)
            return _targetTwoGuid;

        return ObjectGuid::Empty;
    }

    void ExecuteEvent(uint32 eventId) override
    {
        me->GetSpellHistory()->ResetAllCooldowns();
        switch (eventId)
        {
            case EVENT_MANAFANG:
            {
                CreatureList spiders;

                me->GetCreatureListWithEntryInGrid(spiders, NPC_VICIOUS_MANAFANG);

                if (!spiders.empty())
                {
                    Creature* spider = nullptr;

                    while (!spider)
                    {
                        spider = Trinity::Containers::SelectRandomContainerElement(spiders);

                        if (spider && !spider->HasReactState(REACT_AGGRESSIVE))
                            spider->GetAI()->DoAction(ACTION_ACTIVATE_SPIDER);
                        else
                            spider = nullptr;
                    }
                }

                events.ScheduleEvent(EVENT_MANAFANG, 20s);
                break;
            }

            case EVENT_BLINK_STRIKES:
            {
                _victimGUID = me->GetVictim()->GetGUID();

                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, NonMeleeTargetSelector(me, true)))
                    DoCast(target, SPELL_BLINK_STRIKES, true);
                else
                    DoCastVictim(SPELL_BLINK_STRIKES, true);

                events.ScheduleEvent(EVENT_BLINK_STRIKES_TANK, 1s);
                events.ScheduleEvent(EVENT_BLINK_STRIKES, 30s);
                events.ScheduleEvent(EVENT_NETHER_VENOM, 10s);
                break;
            }

            case EVENT_BLINK_STRIKES_TANK:
            {
                if (ObjectAccessor::GetPlayer(*me, _victimGUID))
                    DoCast(ObjectAccessor::GetPlayer(*me, _victimGUID), SPELL_BLINK_STRIKES, true);

                break;
            }

            case EVENT_TANGLED_WEB:
            {
                DoCast(me, SPELL_TANGLED_WEB);
                break;
            }

            case EVENT_NETHER_VENOM:
            {
                DoCast(me, SPELL_NETHER_VENOM_AOE);
                events.ScheduleEvent(EVENT_TANGLED_WEB, 6s);
                break;
            }
        }
    }

private:
    ObjectGuid _targetOneGuid, _targetTwoGuid;
    ObjectGuid _victimGUID;
};

struct npc_arc_vicious_manafang : public ScriptedAI
{
    npc_arc_vicious_manafang(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->AddUnitMovementFlag(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_DISABLE_GRAVITY);

        _isInLand = false;
        _isInPlayer = false;
        _target = nullptr;
        _damage = 0;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && !_isInLand && id == 0)
        {
            _isInLand = true;
            auto* dummy = ObjectAccessor::GetCreature(*me, _dummyGUID);

            if (dummy)
                dummy->RemoveAllAuras();

            me->CastStop();
            me->RemoveAllAuras();
            me->SetDisableGravity(false);
            me->SetReactState(REACT_AGGRESSIVE);
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            me->RemoveUnitMovementFlag(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_DISABLE_GRAVITY);
            _events.ScheduleEvent(EVENT_DEVOUR, 10s);
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/, SpellInfo const* /*spellInfo*/) override
    {
        if (_isInPlayer)
        {
            _damage += damage;

            if (_damage >= (me->GetMaxHealth() * 0.3f))
            {
                _damage = 0;
                _isInPlayer = false;
                _events.RescheduleEvent(EVENT_DEVOUR, 15s);
                me->CastStop();
                if (_target)
                    _target->RemoveAurasDueToSpell(SPELL_DEVOUR_DMG);
            }
        }
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id == DATA_SPIDER_BEAM)
            _dummyGUID = guid;
        else if (id == DATA_TRAPPED_PLAYER)
        {
            _target = ObjectAccessor::GetPlayer(*me, guid);
            _isInPlayer = true;
            _damage = 0;
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ACTIVATE_SPIDER)
        {
            auto* dummy = ObjectAccessor::GetCreature(*me, _dummyGUID);
            auto* naltira = me->FindNearestCreature(BOSS_NALTIRA, 100.f, true);

            if (dummy && naltira)
            {
                Position pos = dummy->GetPosition();
                pos.m_positionZ = naltira->GetPositionZ();
                me->GetMotionMaster()->MovePoint(0, pos);
            }
        }
        else if (action == ACTION_CAST_DEVOUR)
        {
            if (_target)
                me->CastSpell(_target, SPELL_DEVOUR, false);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_DEVOUR)
            {
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, NonTankTargetSelector(me, true)))
                    DoCast(target, SPELL_DEVOUR_DMG, true);
                else
                    DoCastVictim(SPELL_DEVOUR_DMG, true);

                _events.ScheduleEvent(EVENT_DEVOUR, 15s);
            }
        }

        if (me->HasReactState(REACT_AGGRESSIVE))
            me->DoMeleeAttackIfReady();
    }

private:
    Unit* _target;
    ObjectGuid _dummyGUID;
    bool _isInLand, _isInPlayer;
    EventMap _events;
    uint32 _damage;
};

//199810
class spell_blink_strikes : public SpellScript
{
    PrepareSpellScript(spell_blink_strikes);

    void HandleAfterHit()
    {
        if (!GetCaster()->ToCreature())
            return;

        GetCaster()->ToCreature()->SetReactState(REACT_PASSIVE);
        GetCaster()->AddUnitState(UNIT_STATE_ROOT);
        GetCaster()->AttackStop();
        GetCaster()->StopMoving();
        GetCaster()->CastSpell(GetCaster(), SPELL_BLINK_STRIKES_DMG, false);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_blink_strikes::HandleAfterHit);
    }
};

//199811
class spell_blink_strikes_dmg : public AuraScript
{
    PrepareAuraScript(spell_blink_strikes_dmg);

    void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (!GetCaster()->ToCreature())
            return;

        GetCaster()->ClearUnitState(UNIT_STATE_ROOT);
        GetCaster()->ToCreature()->SetReactState(REACT_AGGRESSIVE);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_blink_strikes_dmg::HandleOnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

//200227
class spell_tangled_web : public SpellScript
{
    PrepareSpellScript(spell_tangled_web);

    bool Load() override
    {
        _calls = 0;
        return true;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (!GetHitUnit())
            return;

        if (_calls == 0)
            GetCaster()->GetAI()->SetGUID(GetHitUnit()->GetGUID(), DATA_TANGLED_WEB_TARGET_1);
        else
            GetCaster()->GetAI()->SetGUID(GetHitUnit()->GetGUID(), DATA_TANGLED_WEB_TARGET_2);

        _calls++;

        GetHitUnit()->CastSpell(GetCaster(), SPELL_TANGLED_WEB_JUMP, true);
        GetCaster()->CastSpell(GetHitUnit(), SPELL_TANGLED_WEB_DMG, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_tangled_web::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }

private:
    uint8 _calls;
};

//200284
class spell_tangled_web_dmg : public AuraScript
{
    PrepareAuraScript(spell_tangled_web_dmg);

    bool Load() override
    {
        if (GetCaster()->GetAI())
        {
            _targetOne = GetCaster()->GetAI()->GetGUID(DATA_TANGLED_WEB_TARGET_1);
            _targetTwo = GetCaster()->GetAI()->GetGUID(DATA_TANGLED_WEB_TARGET_2);
        }

        return true;
    }

    void HandleOnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* targetOne = ObjectAccessor::GetPlayer(*GetCaster(), _targetOne);
        Player* targetTwo = ObjectAccessor::GetPlayer(*GetCaster(), _targetTwo);

        if (targetOne && targetTwo)
            targetOne->CastSpell(targetTwo, SPELL_TANGLED_WEB_BEAM, true);
    }

    void HandleOnPeriodic(AuraEffect const* /*aurEffect*/)
    {
        if (!GetUnitOwner())
            return;

        GetUnitOwner()->CastSpell(GetUnitOwner(), SPELL_TANGLED_WEB_VISUAL_AOE, true);

        Player* targetOne = ObjectAccessor::GetPlayer(*GetCaster(), _targetOne);
        Player* targetTwo = ObjectAccessor::GetPlayer(*GetCaster(), _targetTwo);

        if (targetOne && targetTwo)
        {
            if (targetOne->GetDistance2d(targetTwo) >= 30.0f)
            {
                targetOne->RemoveAurasDueToSpell(SPELL_TANGLED_WEB_DMG);
                targetTwo->RemoveAurasDueToSpell(SPELL_TANGLED_WEB_DMG);
                targetOne->RemoveAurasDueToSpell(SPELL_TANGLED_WEB_BEAM);
                targetTwo->RemoveAurasDueToSpell(SPELL_TANGLED_WEB_BEAM);
            }
        }
    }

    void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetUnitOwner()->RemoveAurasDueToSpell(SPELL_TANGLED_WEB_BEAM);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_tangled_web_dmg::HandleOnApply, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_tangled_web_dmg::HandleOnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }

private:
    ObjectGuid _targetOne;
    ObjectGuid _targetTwo;
};

//199956
class spell_nether_venom : public SpellScript
{
    PrepareSpellScript(spell_nether_venom);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (!GetHitUnit())
            return;

        Unit* target = GetHitUnit();

        GetCaster()->CastSpell(target, SPELL_NETHER_VENOM, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_nether_venom::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

//200036
class spell_nether_venom_dmg : public SpellScript
{
    PrepareSpellScript(spell_nether_venom_dmg);

    void HandleMissile(SpellEffIndex /*effIndex*/)
    {
        if (!GetHitDest())
            return;

        WorldLocation const& pos = *GetHitDest();

        GetCaster()->CastSpell(Position(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ()), SPELL_NETHER_VENOM_AREA, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_nether_venom_dmg::HandleMissile, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
    }
};

//224425
class spell_arc_devour : public SpellScript
{
    PrepareSpellScript(spell_arc_devour);

    void HandleAfterHit()
    {
        if (!GetHitUnit())
            return;

        GetCaster()->EnterVehicle(GetHitUnit());
        GetCaster()->GetAI()->SetGUID(GetHitUnit()->GetGUID(), DATA_TRAPPED_PLAYER);
        GetCaster()->GetAI()->DoAction(ACTION_CAST_DEVOUR);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_arc_devour::HandleAfterHit);
    }
};

struct at_arc_nether_venom : public AreaTriggerAI
{
    at_arc_nether_venom(AreaTrigger* at) : AreaTriggerAI(at) { }

    void OnUnitEnter(Unit* target) override
    {
        if (!target)
            return;

        if (target->GetTypeId() == TYPEID_PLAYER)
            target->CastSpell(target, SPELL_NETHER_VENOM_DMG, true);
    }

    void OnUnitExit(Unit* target, AreaTriggerExitReason /*reason*/) override
    {
        if (!target)
            return;

        if (target->GetTypeId() == TYPEID_PLAYER)
            target->RemoveAurasDueToSpell(SPELL_NETHER_VENOM_DMG);
    }
};


void AddSC_boss_naltira()
{
    RegisterCreatureAI(boss_naltira);
    RegisterCreatureAI(npc_arc_vicious_manafang);
    RegisterAreaTriggerAI(at_arc_nether_venom);
    RegisterSpellScript(spell_blink_strikes);
    RegisterSpellScript(spell_blink_strikes_dmg);
    RegisterSpellScript(spell_tangled_web);
    RegisterSpellScript(spell_tangled_web_dmg);
    RegisterSpellScript(spell_nether_venom);
    RegisterSpellScript(spell_nether_venom_dmg);
    RegisterSpellScript(spell_arc_devour);
}