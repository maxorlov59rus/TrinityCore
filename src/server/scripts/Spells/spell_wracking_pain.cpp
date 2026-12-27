#include "ScriptMgr.h"
#include "SpellScript.h"

enum WrackingPainCreatures
{
    NPC_CRIMSON_CABALIST       = 169196,
    NPC_CRIMSON_CABALIST_ALT   = 169470,
};

// 329181 - Wracking Pain: Denathrius strikes players and Cabalists in the direction of his current target.
class spell_wracking_pain : public SpellScript
{
    PrepareSpellScript(spell_wracking_pain);

    static bool IsValidVictim(WorldObject* object)
    {
        Unit* unit = object ? object->ToUnit() : nullptr;
        if (!unit || !unit->IsAlive())
            return false;

        if (unit->IsPlayer())
            return true;

        return unit->GetEntry() == NPC_CRIMSON_CABALIST || unit->GetEntry() == NPC_CRIMSON_CABALIST_ALT;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object) { return !IsValidVictim(object); });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_wracking_pain::FilterTargets, EFFECT_0, TARGET_UNIT_RECT_CASTER);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_wracking_pain::FilterTargets, EFFECT_1, TARGET_UNIT_RECT_CASTER_ENEMY);
    }
};

void AddSC_spell_wracking_pain()
{
    RegisterSpellScript(spell_wracking_pain);
}
