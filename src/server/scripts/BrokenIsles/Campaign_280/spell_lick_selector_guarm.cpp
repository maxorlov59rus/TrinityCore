// spell_lick_selector_guarm — каркас C++-скрипта TrinityCore (12.x)
// Кампания 280 «Штормхейм»; ScriptName: spell_lick_selector_guarm
// Привязки: спелл 228226; спелл 228246; спелл 228250
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_lick_selector_guarm : public SpellScript
{
    PrepareSpellScript(spell_lick_selector_guarm);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_lick_selector_guarm::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_lick_selector_guarm()
{
    RegisterSpellScript(spell_lick_selector_guarm);
}
