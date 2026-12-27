// spell_remnant_of_a_fallen_king_remorseless_winter_periodic — каркас C++-скрипта TrinityCore (12.x)
// Кампания 1 «Военная кампания»; ScriptName: spell_remnant_of_a_fallen_king_remorseless_winter_periodic
// Привязки: спелл 362543
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_remnant_of_a_fallen_king_remorseless_winter_periodic : public SpellScript
{
    PrepareSpellScript(spell_remnant_of_a_fallen_king_remorseless_winter_periodic);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_remnant_of_a_fallen_king_remorseless_winter_periodic::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_remnant_of_a_fallen_king_remorseless_winter_periodic()
{
    RegisterSpellScript(spell_remnant_of_a_fallen_king_remorseless_winter_periodic);
}
