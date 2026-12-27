#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellAuras.h"

enum CleansingPainSpells
{
    SPELL_CLEANSING_PAIN_BURDEN_OF_SIN = 326699,
    SPELL_CLEANSING_PAIN_ECHO_OF_SIN   = 326807,
};

int32 constexpr CleansingPainBurdenStacks = 2;
int32 constexpr CleansingPainMissingBurdenDamageMultiplier = 4; // +300% damage without Burden of Sin

// 326707 - Cleansing Pain: players with Burden of Sin lose 2 stacks and summon an Echo of Sin;
// players without Burden of Sin receive 300% increased damage from this ability.
class spell_cleansing_pain : public SpellScript
{
    PrepareSpellScript(spell_cleansing_pain);

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        if (Aura* burden = target->GetAura(SPELL_CLEANSING_PAIN_BURDEN_OF_SIN))
        {
            burden->ModStackAmount(-CleansingPainBurdenStacks);
            target->CastSpell(target, SPELL_CLEANSING_PAIN_ECHO_OF_SIN, true);
        }
        else
            SetHitDamage(GetHitDamage() * CleansingPainMissingBurdenDamageMultiplier);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_cleansing_pain::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_spell_cleansing_pain()
{
    RegisterSpellScript(spell_cleansing_pain);
}
