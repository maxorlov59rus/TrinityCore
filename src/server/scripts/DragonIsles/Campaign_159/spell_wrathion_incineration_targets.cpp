// spell_wrathion_incineration_targets — каркас C++-скрипта TrinityCore (12.x)
// Кампания 159 «Пробуждение драктиров»; ScriptName: spell_wrathion_incineration_targets
// Привязки: спелл 306111
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_wrathion_incineration_targets : public SpellScript
{
    PrepareSpellScript(spell_wrathion_incineration_targets);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_wrathion_incineration_targets::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_wrathion_incineration_targets()
{
    RegisterSpellScript(spell_wrathion_incineration_targets);
}
