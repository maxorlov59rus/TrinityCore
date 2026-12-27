// spell_headlong_charge_trigger — каркас C++-скрипта TrinityCore (12.x)
// Кампания 280 «Штормхейм»; ScriptName: spell_headlong_charge_trigger
// Привязки: спелл 227816
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_headlong_charge_trigger : public SpellScript
{
    PrepareSpellScript(spell_headlong_charge_trigger);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_headlong_charge_trigger::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_headlong_charge_trigger()
{
    RegisterSpellScript(spell_headlong_charge_trigger);
}
