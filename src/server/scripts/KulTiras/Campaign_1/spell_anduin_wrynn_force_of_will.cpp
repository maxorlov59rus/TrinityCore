// spell_anduin_wrynn_force_of_will — каркас C++-скрипта TrinityCore (12.x)
// Кампания 1 «Военная кампания»; ScriptName: spell_anduin_wrynn_force_of_will
// Привязки: спелл 368913
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_anduin_wrynn_force_of_will : public SpellScript
{
    PrepareSpellScript(spell_anduin_wrynn_force_of_will);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_anduin_wrynn_force_of_will::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_anduin_wrynn_force_of_will()
{
    RegisterSpellScript(spell_anduin_wrynn_force_of_will);
}
