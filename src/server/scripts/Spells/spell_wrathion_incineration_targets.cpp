#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellAuras.h"
#include <algorithm>
#include <random>
#include <vector>

enum WrathionIncinerationSpells
{
    SPELL_WRATHION_INCINERATION = 306163,
};

uint32 constexpr MaxWrathionIncinerationTargets = 5;

// 306111 - Incineration: ignites random targets with Incineration (306163).
class spell_wrathion_incineration_targets : public SpellScript
{
    PrepareSpellScript(spell_wrathion_incineration_targets);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Unit* unit = target ? target->ToUnit() : nullptr;
            return !unit || !unit->IsAlive() || !unit->IsPlayer() || unit->HasAura(SPELL_WRATHION_INCINERATION);
        });

        if (targets.size() <= MaxWrathionIncinerationTargets)
            return;

        std::vector<WorldObject*> selected(targets.begin(), targets.end());
        std::shuffle(selected.begin(), selected.end(), std::mt19937{ std::random_device{}() });
        targets.assign(selected.begin(), selected.begin() + MaxWrathionIncinerationTargets);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target || target->HasAura(SPELL_WRATHION_INCINERATION))
            return;

        caster->CastSpell(target, SPELL_WRATHION_INCINERATION, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_wrathion_incineration_targets::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_wrathion_incineration_targets::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_wrathion_incineration_targets()
{
    RegisterSpellScript(spell_wrathion_incineration_targets);
}
