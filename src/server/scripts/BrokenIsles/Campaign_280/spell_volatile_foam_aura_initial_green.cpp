// spell_volatile_foam_aura_initial_green — каркас C++-скрипта TrinityCore (12.x)
// Кампания 280 «Штормхейм»; ScriptName: spell_volatile_foam_aura_initial_green
// Привязки: спелл 228810
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_volatile_foam_aura_initial_green : public SpellScript
{
    PrepareSpellScript(spell_volatile_foam_aura_initial_green);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_volatile_foam_aura_initial_green::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_volatile_foam_aura_initial_green()
{
    RegisterSpellScript(spell_volatile_foam_aura_initial_green);
}
