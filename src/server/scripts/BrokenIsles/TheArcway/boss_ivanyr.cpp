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
#include "AreaTriggerAI.h"
#include "SpellAuraEffects.h"
#include "the_arcway.h"
#include "AreaTriggerTemplate.h"
#include "SpellHistory.h"
#include "Spell.h"
#include "SpellScript.h"
#include "SpellAuras.h"
#include "Player.h"
#include "G3D/LineSegment.h"

enum Spells
{
    SPELL_OVERCHARGE_MANA   = 196392,
    SPELL_OVERCHARGE        = 196396,
    SPELL_CHARGED_BOLT_AURA = 220581,
    SPELL_CHARGED_BOLT_DMG  = 220597,
    SPELL_CHARGED_BOLT_AREA = 220569,
    SPELL_ARCANE_BLAST      = 196357,
    SPELL_VOLATILE_MAGIC    = 196562,
    SPELL_NETHER_LINK       = 196804,
    SPELL_NETHER_LINK_VISUAL= 196805,
    SPELL_NETHER_LINK_AREA  = 196806,
    SPELL_NETHER_LINK_DMG   = 196824,
};

enum Events
{
    EVENT_OVERCHARGE_MANA   = 1,
    EVENT_ARCANE_BLAST      = 2,
    EVENT_VOLATILE_MAGIC    = 3,
    EVENT_NETHER_LINK       = 4,
};

enum Says
{
    SAY_INTRO           = 0,
    SAY_AGGRO           = 1,
    SAY_VOLATILE_MAGIC  = 2,
    SAY_KILL            = 3,
    SAY_DEATH           = 4,
    SAY_OVERCHARGUE     = 5,
};

enum Data
{
    DATA_NETHER_LINK_VERTEX_ONE     = 1,
    DATA_NETHER_LINK_VERTEX_TWO     = 2,
    DATA_NETHER_LINK_VERTEX_THREE   = 3,
};

enum Actions
{
    ACTION_INTERRUPT_OVERCHARGE = 1,
    ACTION_CREATE_TRIANGLE      = 2,
};

constexpr uint32 POINT_OVERCHARGE               = 1;
constexpr uint32 NPC_NIGHT_CRYSTAL              = 98734;
constexpr uint32 SPELL_VISUAL_OVERCHARGE        = 51100;

struct boss_ivanyr : public BossAI
{
    boss_ivanyr(Creature* creature) : BossAI(creature, DATA_IVANYR)
    {
        _vertexsGuid.fill(ObjectGuid::Empty);
        _vertexs.fill(G3D::Vector2(0,0));
        _triangleCreated = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        me->SetReactState(REACT_AGGRESSIVE);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_ARCANE_BLAST, 1s);
        events.ScheduleEvent(EVENT_VOLATILE_MAGIC, 15s);
        events.ScheduleEvent(EVENT_NETHER_LINK, 25s);
        events.ScheduleEvent(EVENT_OVERCHARGE_MANA, 30s);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        switch (id)
        {
            case DATA_NETHER_LINK_VERTEX_ONE:
                _vertexsGuid.at(0) = guid;
                break;

            case DATA_NETHER_LINK_VERTEX_TWO:
                _vertexsGuid.at(1) = guid;
                break;

            case DATA_NETHER_LINK_VERTEX_THREE:
                _vertexsGuid.at(2) = guid;
                break;
        }
    }

    ObjectGuid GetGUIDData(int32 id) const
    {
        switch (id)
        {
            case DATA_NETHER_LINK_VERTEX_ONE:
                return _vertexsGuid.at(0);

            case DATA_NETHER_LINK_VERTEX_TWO:
                return _vertexsGuid.at(1);

            case DATA_NETHER_LINK_VERTEX_THREE:
                return _vertexsGuid.at(2);

            default : return ObjectGuid::Empty;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Creature* crystal = me->FindNearestCreature(NPC_NIGHT_CRYSTAL, 500.f);

        if (crystal)
        {
            crystal->RemoveAllAuras();
            crystal->RemoveAllAreaTriggers();
        }

        Talk(SAY_DEATH);
        _JustDied();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim && victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_OVERCHARGE)
        {
            Talk(SAY_OVERCHARGUE);
            Creature* crystal = me->FindNearestCreature(NPC_NIGHT_CRYSTAL, 500.f);

            if (crystal)
            {
                me->SetFacingToObject(crystal);
                me->CastSpell(crystal, SPELL_OVERCHARGE_MANA, false);
            }
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_INTERRUPT_OVERCHARGE)
        {
            events.ScheduleEvent(EVENT_ARCANE_BLAST, 1s);
            events.ScheduleEvent(EVENT_VOLATILE_MAGIC, 15s);
            events.ScheduleEvent(EVENT_NETHER_LINK, 18s);
        }
        else if (action == ACTION_CREATE_TRIANGLE && !_triangleCreated)
        {
            _triangleCreated = true;

            Player* targetOne = ObjectAccessor::GetPlayer(*me, _vertexsGuid.at(0));
            Player* targetTwo = ObjectAccessor::GetPlayer(*me, _vertexsGuid.at(1));
            Player* targetThree = ObjectAccessor::GetPlayer(*me, _vertexsGuid.at(2));

            if (!targetOne || !targetTwo || !targetThree)
                return;

            G3D::Vector2 v1 = { targetOne->GetPositionX(),  targetOne->GetPositionY()};
            G3D::Vector2 v2 = { targetTwo->GetPositionX(),  targetTwo->GetPositionY()};
            G3D::Vector2 v3 = { targetThree->GetPositionX(), targetThree->GetPositionY()};
            G3D::Vector2 mid_1 = (v1 + v2)/2;
            G3D::Vector2 mid_two = (v1 + v3)/2;
            G3D::Vector2 mid_three = (v2 + v3)/2;

            G3D::LineSegment2D median_1 = G3D::LineSegment2D::fromTwoPoints(mid_1, v3);
            G3D::LineSegment2D median_2 = G3D::LineSegment2D::fromTwoPoints(mid_two, v2);
            G3D::LineSegment2D median_3 = G3D::LineSegment2D::fromTwoPoints(mid_three, v1);

            G3D::Vector2 interPoint_1 = median_1.intersection(median_2);

            G3D::Vector2 const& center = interPoint_1;
            _vertexs.at(0) = v3 - center;
            _vertexs.at(1) = v2 - center;
            _vertexs.at(2) = v3 - center;

            me->CastSpell(Position(center.x, center.y, me->GetPositionZ()), SPELL_NETHER_LINK_AREA, true);
        }
    }

    void SpellHit(WorldObject* /*who*/, SpellInfo const* spell) override
    {
        if (!spell)
            return;

        if (spell->HasEffect(SPELL_EFFECT_INTERRUPT_CAST))
        {
            Spell* currSpell = me->GetCurrentSpell(CURRENT_CHANNELED_SPELL);

            if (currSpell && currSpell->GetSpellInfo()->Id == SPELL_OVERCHARGE_MANA)
            {
                me->CastStop();
                DoAction(ACTION_INTERRUPT_OVERCHARGE);
            }
        }
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        Creature* crystal = me->FindNearestCreature(NPC_NIGHT_CRYSTAL, 500.f);

        if (crystal)
        {
            crystal->RemoveAllAuras();
            crystal->RemoveAllAreaTriggers();
        }
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CreatureAI::EnterEvadeMode(why);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        me->GetSpellHistory()->ResetAllCooldowns();
        switch (eventId)
        {
            case EVENT_ARCANE_BLAST:
            {
                DoCastVictim(SPELL_ARCANE_BLAST);
                events.ScheduleEvent(EVENT_ARCANE_BLAST, 2s);
                break;
            }

            case EVENT_NETHER_LINK:
            {
                _triangleCreated = false;
                DoCast(me, SPELL_NETHER_LINK);
                events.ScheduleEvent(EVENT_NETHER_LINK, 30s);
                break;
            }

            case EVENT_OVERCHARGE_MANA:
            {
                events.DelayEvents(5s);
                me->GetMotionMaster()->MovePoint(POINT_OVERCHARGE, me->GetHomePosition());
                events.ScheduleEvent(EVENT_OVERCHARGE_MANA, 45s);
                break;
            }

            case EVENT_VOLATILE_MAGIC:
            {
                Talk(SAY_VOLATILE_MAGIC);
                DoCast(me, SPELL_VOLATILE_MAGIC);
                events.ScheduleEvent(EVENT_VOLATILE_MAGIC, 30s);
                break;
            }
        }
    }

private:
    std::array<G3D::Vector2, 3> _vertexs;
    std::array<ObjectGuid, 3> _vertexsGuid;
    bool _triangleCreated;
};

//196804
class spell_nether_link : public SpellScript
{
    PrepareSpellScript(spell_nether_link);

    bool Load() override
    {
        _playerCounter = 0;
        return true;
    }

    void HandleOnCast()
    {
        std::list<ObjectGuid> _guids;
        std::vector<Player*> players;

        GetCaster()->GetPlayerListInGrid(players, 250.f);

        for (auto& it : players)
        {
            if (_guids.size() >= 3)
                break;

            if (it)
                _guids.push_back(it->GetGUID());
        }

        for (auto& it : _guids)
        {
            Player* ptr = ObjectAccessor::GetPlayer(*GetCaster(), it);

            if (!ptr)
                continue;

            GetCaster()->CastSpell(ptr, SPELL_NETHER_LINK_VISUAL, true);

            switch (_playerCounter++)
            {
                case 0:
                    GetCaster()->GetAI()->SetGUID(ptr->GetGUID(), DATA_NETHER_LINK_VERTEX_ONE);
                    break;

                case 1:
                    GetCaster()->GetAI()->SetGUID(ptr->GetGUID(), DATA_NETHER_LINK_VERTEX_TWO);
                    break;

                case 2:
                    GetCaster()->GetAI()->SetGUID(ptr->GetGUID(), DATA_NETHER_LINK_VERTEX_THREE);
                    break;

                default : break;
            }
        }
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_nether_link::HandleOnCast);
    }

private:
    uint8 _playerCounter;
};

//196824
class spell_nether_link_dmg : public AuraScript
{
    PrepareAuraScript(spell_nether_link_dmg);

    void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetCaster()->GetTypeId() != TYPEID_PLAYER)
            GetCaster()->GetAI()->DoAction(ACTION_CREATE_TRIANGLE);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_nether_link_dmg::HandleOnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

//196392
class spell_overcharge_mana : public AuraScript
{
    PrepareAuraScript(spell_overcharge_mana);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, SPELL_OVERCHARGE, true);
    }

    void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (!GetUnitOwner())
            return;

        if (AuraEffect* auraEff = GetUnitOwner()->GetAuraEffect(SPELL_CHARGED_BOLT_AURA, EFFECT_0))
            auraEff->SetPeriodicTimer(auraEff->GetPeriodicTimer() > 250 ? auraEff->GetPeriodicTimer() - 250 : 250);
        else
            GetUnitOwner()->CastSpell(GetUnitOwner(), SPELL_CHARGED_BOLT_AURA, true);

        if (auto* ptr = GetCaster()->ToCreature())
            ptr->GetAI()->DoAction(ACTION_INTERRUPT_OVERCHARGE);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_overcharge_mana::HandleOnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_overcharge_mana::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

//220581
class spell_charged_bolt : public AuraScript
{
    PrepareAuraScript(spell_charged_bolt);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (GetCaster())
            GetCaster()->CastSpell(GetCaster(), SPELL_CHARGED_BOLT_AREA, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_charged_bolt::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

struct at_arc_charged_bolt : public AreaTriggerAI
{
    at_arc_charged_bolt(AreaTrigger* at) : AreaTriggerAI(at) { }

    void SetupSpline()
    {
        if (!at->GetCaster())
            return;

        std::vector<G3D::Vector3> points;
        float dist = 100.f;

        G3D::Vector3 src = { at->GetPositionX(), at->GetPositionY(), at->GetPositionZ() };
        G3D::Vector3 tgt;

        tgt.x = src.x + (dist * cosf(frand(3.93f, 6.20f)));
        tgt.y = src.y + (dist * sinf(frand(3.93f, 6.20f)));
        tgt.z = src.z;

        float dx = (tgt.x - src.x);
        float dy = (tgt.y - src.y);

        for (uint32 i = 0; i < 100; ++i)
        {
            src.x += (dx/dist);
            src.y += (dy/dist);

            points.push_back(src);
        }

        at->InitSplines(points, at->GetDuration());
    }

    void OnInitialize() override
    {
        SetupSpline();
    }

    void OnUnitEnter(Unit* target) override
    {
        if (!target)
            return;

        if (target->GetTypeId() != TYPEID_PLAYER)
            return;

        target->CastSpell(target, SPELL_CHARGED_BOLT_DMG, true);
    }

    void OnUnitExit(Unit* target, AreaTriggerExitReason /*reason*/) override
    {
        if (!target)
            return;

        if (target->GetTypeId() != TYPEID_PLAYER)
            return;

        target->RemoveAurasDueToSpell(SPELL_CHARGED_BOLT_DMG);
    }
};

struct at_arc_nether_link : public AreaTriggerAI
{
    at_arc_nether_link(AreaTrigger* at) : AreaTriggerAI(at) { }

    void OnUnitEnter(Unit* target) override
    {
        if (target && target->GetTypeId() == TYPEID_PLAYER)
            target->CastSpell(target, SPELL_NETHER_LINK_DMG, true);
    }

    void OnUnitExit(Unit* target, AreaTriggerExitReason /*reason*/) override
    {
        if (target && target->GetTypeId() == TYPEID_PLAYER)
            target->RemoveAurasDueToSpell(SPELL_NETHER_LINK_DMG);
    }
};

void AddSC_boss_ivanyr()
{
    RegisterCreatureAI(boss_ivanyr);
    RegisterAreaTriggerAI(at_arc_charged_bolt);
    RegisterAreaTriggerAI(at_arc_nether_link);
    RegisterSpellScript(spell_charged_bolt);
    RegisterSpellScript(spell_overcharge_mana);
    RegisterSpellScript(spell_nether_link);
    RegisterSpellScript(spell_nether_link_dmg);
}