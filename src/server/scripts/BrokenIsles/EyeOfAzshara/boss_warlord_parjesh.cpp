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

#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "Unit.h"
#include "eye_of_azshara.h"

enum Says
{
    SAY_INTRO           = 0,
    SAY_INTRO_1         = 1,
    SAY_AGGRO           = 2,
    SAY_CALL            = 3,
    SAY_SPEAR_NPC       = 4,
    SAY_TARGET          = 5,
    SAY_SPEAR_PLR       = 6,
    SAY_ENRAGE          = 7,
    SAY_DEATH           = 8,
    // 9 - Сш-ш!.. Сокруши их!  10 - Ха-ха, от меня не спрятаться!    (пока хз, куда)
};

enum Spells
{
    SPELL_EMPTY_ENERGY              = 202146,
    SPELL_ENERGIZE                  = 202143,
    SPELL_CALL_REINFORCEMENTS_1     = 192072,
    SPELL_CALL_REINFORCEMENTS_2     = 192073,
    SPELL_CALL_REINFORCEMENTS       = 196563, //Heroic+
    SPELL_THROW_SPEAR               = 192131,
    SPELL_CRASHING_WAVE             = 191900,
    SPELL_IMPALING_SPEAR_FILTER     = 191927,
    SPELL_IMPALING_SPEAR_FIXATE     = 192094,
    SPELL_IMPALING_SPEAR            = 191946,
    SPELL_IMPALING_SPEAR_DMG_NPC    = 191975,
    SPELL_IMPALING_SPEAR_DMG_PLR    = 191977,
    SPELL_IMPALING_SPEAR_KNOCK      = 193183,
    SPELL_ENRAGE                    = 197064,
};

enum eEvents
{
    EVENT_CALL_REINFORC     = 1,
    EVENT_THROW_SPEAR       = 2,
    EVENT_CRASHING_WAVE     = 3,
    EVENT_IMPALING_SPEAR    = 4,
};

enum eMisc
{
    DATA_TARGET_GUID        = 0,
    NPC_HATECOIL_SHELLBREAKER = 91791,
    NPC_HATECOIL_CRESTRIDER   = 98102,
};

enum eShellbackEvents
{
    EVENT_SHELLBACK_SHOCKWAVE = 1,
    EVENT_SHELLBACK_SHELL     = 2,
};

Position const centrPos = { -3682.64f, 4417.02f, 32.44f };

//91784
struct boss_warlord_parjesh : public BossAI
{
    boss_warlord_parjesh(Creature* creature) : BossAI(creature, DATA_WARLORD_PARJESH) {}

    bool randSum = false;
    bool enrage = false;
    bool introDone = false;
    bool introDone_1 = false;
    ObjectGuid targetPlayer;

    void SetGUID(ObjectGuid const& guid, int32 type) override
    {
        if (type == DATA_TARGET_GUID)
            targetPlayer = guid;
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        if (type == DATA_TARGET_GUID)
            return targetPlayer;

        return ObjectGuid::Empty;
    }

    void Reset() override
    {
        _Reset();
        me->RemoveAurasDueToSpell(SPELL_ENERGIZE);
        me->RemoveAurasDueToSpell(SPELL_ENRAGE);
        DoCastSelf(SPELL_EMPTY_ENERGY, CastSpellExtraArgs(true));
        randSum = false;
        enrage = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        Talk(SAY_AGGRO);
        _JustEngagedWith(who);
        DoCastSelf(SPELL_ENERGIZE, CastSpellExtraArgs(true));

        events.RescheduleEvent(EVENT_CALL_REINFORC, Milliseconds(3500 + urand(0, 1000)));
        events.RescheduleEvent(EVENT_THROW_SPEAR, 11000ms);
        events.RescheduleEvent(EVENT_CRASHING_WAVE, 3000ms);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!who->IsPlayer())
            return;

        if (!introDone && me->IsWithinDistInMap(who, 190.0f))
        {
            introDone = true;
            Talk(SAY_INTRO);
        }
        if (!introDone_1 && me->IsWithinDistInMap(who, 100.0f))
        {
            introDone_1 = true;
            Talk(SAY_INTRO_1);
        }
        BossAI::MoveInLineOfSight(who);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        events.RescheduleEvent(EVENT_IMPALING_SPEAR, 0ms);
    }

    void SpellHitTarget(WorldObject* target, const SpellInfo* spell) override
    {
        Unit* unitTarget = target->ToUnit();
        if (!unitTarget)
            return;

        switch (spell->Id)
        {
            case SPELL_IMPALING_SPEAR_FILTER:
                Talk(SAY_TARGET, unitTarget);
                SetGUID(unitTarget->GetGUID(), DATA_TARGET_GUID);
                break;
            case SPELL_IMPALING_SPEAR_DMG_NPC:
                Talk(SAY_SPEAR_NPC);
                break;
            case SPELL_IMPALING_SPEAR_DMG_PLR:
                Talk(SAY_SPEAR_PLR);
                DoCast(unitTarget, SPELL_IMPALING_SPEAR_KNOCK, CastSpellExtraArgs(true));
                break;
        }
    }

    void OnSpellCast(const SpellInfo* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_CRASHING_WAVE:
                if (me->GetVictim())
                    me->SetFacingToObject(me->GetVictim());
                break;
            case SPELL_CALL_REINFORCEMENTS:
                DoCastSelf(SPELL_CALL_REINFORCEMENTS_1, CastSpellExtraArgs(true));
                DoCastSelf(SPELL_CALL_REINFORCEMENTS_2, CastSpellExtraArgs(true));
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*dmgType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (me->HealthBelowPct(31) && !enrage)
        {
            enrage = true;
            DoCastSelf(SPELL_ENRAGE, CastSpellExtraArgs(true));
            Talk(SAY_ENRAGE);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (me->GetDistance(me->GetHomePosition()) >= 60.0f)
        {
            EnterEvadeMode(EvadeReason::Other);
            return;
        }

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CALL_REINFORC:
                {
                    if (me->GetMap()->GetDifficultyID() != DIFFICULTY_LFR && me->GetMap()->GetDifficultyID() != DIFFICULTY_NORMAL)
                        DoCast(SPELL_CALL_REINFORCEMENTS);
                    else
                    {
                        if (!randSum)
                        {
                            randSum = true;
                            DoCast(SPELL_CALL_REINFORCEMENTS_1);
                        }
                        else
                        {
                            randSum = false;
                            DoCast(SPELL_CALL_REINFORCEMENTS_2);
                        }
                    }
                    Talk(SAY_CALL);
                    events.RescheduleEvent(EVENT_CALL_REINFORC, Milliseconds(urand(28000, 35000)));
                    break;
                }
                case EVENT_THROW_SPEAR:
                    if (Unit* pTarget = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true))
                        DoCast(pTarget, SPELL_THROW_SPEAR);
                    events.RescheduleEvent(EVENT_THROW_SPEAR, 16000ms);
                    break;
                case EVENT_CRASHING_WAVE:
                    DoCast(SPELL_CRASHING_WAVE);
                    events.RescheduleEvent(EVENT_CRASHING_WAVE, 3000ms);
                    break;
                case EVENT_IMPALING_SPEAR:
                    targetPlayer.Clear();
                    DoCastSelf(SPELL_IMPALING_SPEAR_FILTER, CastSpellExtraArgs(true));
                    break;
            }
        }
        me->DoMeleeAttackIfReady();
    }
};

//trash 91785
struct npc_wandering_shellback : public ScriptedAI
{
    npc_wandering_shellback(Creature* creature) : ScriptedAI(creature) {}

    EventMap events;

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_SHELLBACK_SHOCKWAVE, 15000ms);
        events.RescheduleEvent(EVENT_SHELLBACK_SHELL, 25000ms);
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spell) override
    {
        if (spell->Id == 197141)
        {
            DoCastSelf(15716);
            DoZoneInCombat();
        }

        if (me->HasAura(195103) && caster->GetTypeId() == TYPEID_PLAYER)
            me->CastSpell(caster, 195104);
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
                case EVENT_SHELLBACK_SHOCKWAVE:
                    DoCast(195105);
                    events.RescheduleEvent(EVENT_SHELLBACK_SHOCKWAVE, 15000ms);
                    break;
                case EVENT_SHELLBACK_SHELL:
                    DoCast(195103);
                    events.RescheduleEvent(EVENT_SHELLBACK_SHELL, 25000ms);
                    break;
            }
        }
        me->DoMeleeAttackIfReady();
    }
};

//191946
class spell_parjesh_impaling_spear : public SpellScript
{
    ObjectGuid targetGUID;
    WorldObject* objTarget = nullptr;

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster || targets.empty())
            return;

        targetGUID = caster->AI()->GetGUID(DATA_TARGET_GUID);
        if (!targetGUID)
        {
            targets.clear();
            return;
        }

        Player* pPlayer = ObjectAccessor::GetPlayer(*caster, targetGUID);
        if (!pPlayer)
        {
            targets.clear();
            return;
        }

        std::list<Creature*> creList;
        caster->GetCreatureListWithEntryInGrid(creList, NPC_HATECOIL_SHELLBREAKER, 100.0f);
        caster->GetCreatureListWithEntryInGrid(creList, NPC_HATECOIL_CRESTRIDER, 100.0f);
        for (auto const& trashTarget : creList)
            targets.push_back(trashTarget);

        for (auto const& target : targets)
            if (target->IsInBetween(caster, pPlayer, 3.0f))
                if (!objTarget || (caster->GetDistance(objTarget) > caster->GetDistance(target)))
                    objTarget = target;

        if (!objTarget)
            objTarget = pPlayer;

        targets.clear();
        targets.push_back(objTarget);
    }

    void HandleOnHit()
    {
        if (!GetCaster() || !GetHitUnit())
            return;

        if (GetHitUnit() != objTarget)
            return;

        if (GetHitUnit()->GetTypeId() != TYPEID_PLAYER)
            GetCaster()->CastSpell(GetHitUnit(), SPELL_IMPALING_SPEAR_DMG_NPC, CastSpellExtraArgs(true));
        else
            GetCaster()->CastSpell(GetHitUnit(), SPELL_IMPALING_SPEAR_DMG_PLR, CastSpellExtraArgs(true));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_parjesh_impaling_spear::FilterTargets, EFFECT_0, TARGET_UNIT_CONE_CASTER_TO_DEST_ENEMY);
        OnHit += SpellHitFn(spell_parjesh_impaling_spear::HandleOnHit);
    }
};

//192072, 192073
class spell_parjesh_call_reinforcements : public SpellScript
{
    Position pos;

    void HandleScript(SpellEffIndex effIndex)
    {
        if (effIndex == EFFECT_0)
        {
            pos = centrPos;
            float angle = frand(0.0f, 2.0f * float(M_PI));
            pos.m_positionX = centrPos.GetPositionX() + 38.0f * std::cos(angle);
            pos.m_positionY = centrPos.GetPositionY() + 38.0f * std::sin(angle);
            pos.m_positionZ = GetCaster()->GetMap()->GetHeight(GetCaster()->GetPhaseShift(), pos.m_positionX, pos.m_positionY, pos.m_positionZ + 2.0f);
        }

        GetHitDest()->Relocate(pos);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_parjesh_call_reinforcements::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
        OnEffectLaunch += SpellEffectFn(spell_parjesh_call_reinforcements::HandleScript, EFFECT_1, SPELL_EFFECT_SUMMON);
    }
};

void AddSC_boss_warlord_parjesh()
{
    RegisterEyeOfAzsharaCreatureAI(boss_warlord_parjesh);
    RegisterEyeOfAzsharaCreatureAI(npc_wandering_shellback);
    RegisterSpellScript(spell_parjesh_impaling_spear);
    RegisterSpellScript(spell_parjesh_call_reinforcements);
}