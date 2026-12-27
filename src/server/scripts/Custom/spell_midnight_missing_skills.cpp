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
