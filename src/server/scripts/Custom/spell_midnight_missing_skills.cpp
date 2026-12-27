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
#include "ScriptMgr.h"
#include "SpellScript.h"

// Karesh / Silvermoon Midnight spell scripts not present in current TC tree.
class spell_karesh_mail_overflow_action : public SpellScript
{
    PrepareSpellScript(spell_karesh_mail_overflow_action);

    void HandleTriggerMissile(SpellEffIndex effIndex)
    {
        Unit* caster = GetCaster();
        if (!caster || !caster->IsPlayer())
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_karesh_mail_overflow_action::HandleTriggerMissile, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
    }
};

class spell_karesh_phase_dive : public SpellScript
{
    PrepareSpellScript(spell_karesh_phase_dive);

    void HandleApplyAura(SpellEffIndex effIndex)
    {
        Unit* target = GetHitUnit();
        if (!target || !target->IsAlive() || !target->IsPlayer())
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_karesh_phase_dive::HandleApplyAura, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }
};

class spell_karesh_malekta_aura : public SpellScript
{
    PrepareSpellScript(spell_karesh_malekta_aura);

    void HandleApplyAura(SpellEffIndex effIndex)
    {
        Unit* target = GetHitUnit();
        if (!target || !target->IsAlive())
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_karesh_malekta_aura::HandleApplyAura, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }
};

class spell_silvermoon_lights_summon : public SpellScript
{
    PrepareSpellScript(spell_silvermoon_lights_summon);

    void HandleForceCast(SpellEffIndex effIndex)
    {
        Unit* target = GetHitUnit();
        if (!target || !target->IsAlive() || !target->IsPlayer())
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_silvermoon_lights_summon::HandleForceCast, EFFECT_0, SPELL_EFFECT_FORCE_CAST_2);
    }
};

void AddSC_midnight_missing_spells()
{
    RegisterSpellScript(spell_karesh_mail_overflow_action);
    RegisterSpellScript(spell_karesh_phase_dive);
    RegisterSpellScript(spell_karesh_malekta_aura);
    RegisterSpellScript(spell_silvermoon_lights_summon);
}
