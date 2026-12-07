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

#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "AreaTriggerTemplate.h"
#include "ObjectAccessor.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "tomb_of_sargeras.h"

enum Spells
{
    SPELL_BURNING_ARMOR                 = 231363,
    SPELL_BURNING_ERUPTION              = 231395, // Casted at SPELL_BURNING_ARMOR end

    SPELL_CRASHING_COMET                = 232249,
    SPELL_CRASHING_COMET_DAMAGE         = 230345,

    SPELL_INFERNAL_SPIKE_SUMMON         = 233055,
    SPELL_INFERNAL_SPIKE                = 233019,
    SPELL_INFERNAL_SPIKE_PROTECTION     = 234475,

    SPELL_SHATTERING_STAR               = 233272,
    SPELL_SHATTERING_STAR_AT            = 233279,
    SPELL_SHATTERING_STAR_DAMAGE        = 233281,
    SPELL_SHATTERING_STAR_FINAL_DAMAGE  = 233283,

    SPELL_INFERNAL_BURNING              = 233062,
    SPELL_INFERNAL_BURNING_REMOVE_SPIKES= 233078,
};

enum Misc
{
    NPC_INFERNAL_SPIKE                  = 116976,

    SPELLVISUAL_INFERNAL_SPIKE_DESTROY  = 66119,

    AT_SHATTERING_STAR                  = 13412,
};

struct boss_goroth : public BossAI
{
    boss_goroth(Creature* creature) : BossAI(creature, DATA_GOROTH) { }

    void JustEngagedWith(Unit* attacker) override
    {
        _JustEngagedWith(attacker);

        events.ScheduleEvent(SPELL_BURNING_ARMOR, 16s);
        events.ScheduleEvent(SPELL_CRASHING_COMET, 10s, 20s);
        events.ScheduleEvent(SPELL_INFERNAL_SPIKE_SUMMON, 12s);
        events.ScheduleEvent(SPELL_SHATTERING_STAR, 10s, 20s);
        events.ScheduleEvent(SPELL_INFERNAL_BURNING, 55s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case SPELL_BURNING_ARMOR:
            {
                if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat))
                    DoCast(target, SPELL_BURNING_ARMOR);

                events.Repeat(16s);
                break;
            }
            case SPELL_CRASHING_COMET:
            {
                UnitList targetList;
                SelectTargetList(targetList, 3, SelectTargetMethod::Random, 0, 200.0f, true);

                for (Unit* target : targetList)
                    DoCast(target, SPELL_CRASHING_COMET, true);

                events.Repeat(10s, 20s);
                break;
            }
            case SPELL_INFERNAL_SPIKE_SUMMON:
            {
                UnitList targetList;
                SelectTargetList(targetList, 3, SelectTargetMethod::Random, 0, 200.0f, true);

                for (Unit* target : targetList)
                    DoCast(target, SPELL_INFERNAL_SPIKE_SUMMON);

                events.Repeat(12s);
                break;
            }
            case SPELL_SHATTERING_STAR:
            {
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 2))
                {
                    _shatteringStarTargetGUID = target->GetGUID();
                    DoCast(target, SPELL_SHATTERING_STAR);
                }

                events.Repeat(10s, 20s);
                break;
            }
            case SPELL_INFERNAL_BURNING:
            {
                DoCast(SPELL_INFERNAL_BURNING);
                events.Repeat(55s);
                break;
            }
            default:
                break;
        }
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);

        if (summon->GetEntry() == NPC_INFERNAL_SPIKE)
            summon->CastSpell(summon, SPELL_INFERNAL_SPIKE, false);
    }

    ObjectGuid GetGUID(int32 /*id*/ = 0) const
    {
        return _shatteringStarTargetGUID;
    }

private:
    ObjectGuid _shatteringStarTargetGUID;
};

// 231363
class spell_burning_armor : public AuraScript
{
    PrepareAuraScript(spell_burning_armor);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(nullptr, SPELL_BURNING_ERUPTION, true);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_burning_armor::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 232249
class aura_crashing_comet : public AuraScript
{
    PrepareAuraScript(aura_crashing_comet);

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_CRASHING_COMET_DAMAGE, true);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(aura_crashing_comet::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 230345
class spell_crashing_comet_damage : public SpellScript
{
    PrepareSpellScript(spell_crashing_comet_damage);

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        std::list<Creature*> infernalSpikes;
        target->GetCreatureListWithEntryInGrid(infernalSpikes, NPC_INFERNAL_SPIKE, GetSpellInfo()->GetEffect(EFFECT_0).CalcRadius().Max);

        for (Creature* infernalSpike : infernalSpikes)
        {
            infernalSpike->SendPlaySpellVisual(infernalSpike, SPELLVISUAL_INFERNAL_SPIKE_DESTROY, 0, 0, 1.0f);
            infernalSpike->DespawnOrUnsummon();
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_crashing_comet_damage::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 233062
class spell_infernal_burning : public SpellScript
{
    PrepareSpellScript(spell_infernal_burning);

    void BeforeCastHandler()
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        std::list<Creature*> infernalSpikes;
        caster->GetCreatureListWithEntryInGrid(infernalSpikes, NPC_INFERNAL_SPIKE, 200.0f);

        for (auto reference : caster->GetThreatManager().GetModifiableThreatList())
            for (Creature* spike : infernalSpikes)
                if (spike->IsInBetween(GetCaster(), reference->GetVictim(), 2.0f))
                    reference->GetVictim()->CastSpell(spike, SPELL_INFERNAL_SPIKE_PROTECTION, true);
    }

    void AfterCastHandler()
    {
        if (Creature* caster = GetCaster()->ToCreature())
            for (auto reference : caster->GetThreatManager().GetModifiableThreatList())
                reference->GetVictim()->RemoveAurasDueToSpell(SPELL_INFERNAL_SPIKE_PROTECTION);
    }

    void Register() override
    {
        BeforeCast  += SpellCastFn(spell_infernal_burning::BeforeCastHandler);
        AfterCast   += SpellCastFn(spell_infernal_burning::AfterCastHandler);
    }
};

// 233078
class spell_infernal_burning_remove_spikes : public SpellScript
{
    PrepareSpellScript(spell_infernal_burning_remove_spikes);

    void HandleOnCast()
    {
        std::list<Creature*> infernalSpikes;
        GetCaster()->GetCreatureListWithEntryInGrid(infernalSpikes, NPC_INFERNAL_SPIKE, 200.0f);

        for (Creature* infernalSpike : infernalSpikes)
        {
            infernalSpike->SendPlaySpellVisual(infernalSpike, SPELLVISUAL_INFERNAL_SPIKE_DESTROY, 0, 0, 1.0f);
            infernalSpike->DespawnOrUnsummon();
        }
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_infernal_burning_remove_spikes::HandleOnCast);
    }
};

// 233274
class spell_shattering_star_dummy : public SpellScript
{
    PrepareSpellScript(spell_shattering_star_dummy);

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        if (Creature* goroth = GetHitUnit()->ToCreature())
            if (goroth->AI())
                goroth->CastSpell(GetCaster(), SPELL_SHATTERING_STAR_AT, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_shattering_star_dummy::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

//AT : 13412
//Spell : 233279
struct at_goroth_shattering_star : AreaTriggerAI
{
    at_goroth_shattering_star(AreaTrigger* areatrigger) : AreaTriggerAI(areatrigger) { }

    void OnInitialize() override
    {
        if (Unit* caster = at->GetCaster())
            if (Creature* creCaster = caster->ToCreature())
                if (creCaster->IsAIEnabled())
                    if (Unit* target = ObjectAccessor::GetUnit(*creCaster, static_cast<boss_goroth*>(creCaster->GetAI())->GetGUID()))
                        at->SetPathTarget(target->GetGUID());
    }

    void OnUnitEnter(Unit* unit) override
    {
        if (unit->GetEntry() == NPC_INFERNAL_SPIKE)
        {
            ++_infernalSpikeTouched;
            unit->SendPlaySpellVisual(unit, SPELLVISUAL_INFERNAL_SPIKE_DESTROY, 0, 0, 1.0f);
            unit->ToCreature()->DespawnOrUnsummon();
        }
        else if (Unit* caster = at->GetCaster())
        {
            if (caster->IsValidAttackTarget(unit))
                caster->CastSpell(unit, SPELL_SHATTERING_STAR_DAMAGE, true);
        }
    }

    void OnDestinationReached() override
    {
        if (Unit* caster = at->GetCaster())
            if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_SHATTERING_STAR_FINAL_DAMAGE, caster->GetMap()->GetDifficultyID()))
                if (SpellEffectInfo const* spellEffectInfo = &spellInfo->GetEffect(EFFECT_0))
                    caster->CastSpell(caster, SPELL_SHATTERING_STAR_FINAL_DAMAGE, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellMod(SPELLVALUE_BASE_POINT0, spellEffectInfo->BasePoints / std::max(_infernalSpikeTouched, uint8(1))));

        // TODO : Deal damage to target if _infernalSpikeTouched == 0
        at->Remove();
    }

    uint8 _infernalSpikeTouched = 0;
};

void AddSC_boss_goroth()
{
    RegisterCreatureAI(boss_goroth);

    RegisterSpellScript(spell_burning_armor);
    RegisterSpellScript(aura_crashing_comet);
    RegisterSpellScript(spell_crashing_comet_damage);
    RegisterSpellScript(spell_infernal_burning);
    RegisterSpellScript(spell_infernal_burning_remove_spikes);
    RegisterSpellScript(spell_shattering_star_dummy);

    RegisterAreaTriggerAI(at_goroth_shattering_star);
}
