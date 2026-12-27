// spell_remnant_of_a_fallen_king_army_of_the_dead — каркас C++-скрипта TrinityCore (12.x)
// Кампания 1 «Военная кампания»; ScriptName: spell_remnant_of_a_fallen_king_army_of_the_dead
// Привязки: спелл 362862
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_remnant_of_a_fallen_king_army_of_the_dead : public SpellScript
{
    PrepareSpellScript(spell_remnant_of_a_fallen_king_army_of_the_dead);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_remnant_of_a_fallen_king_army_of_the_dead::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_remnant_of_a_fallen_king_army_of_the_dead()
{
    RegisterSpellScript(spell_remnant_of_a_fallen_king_army_of_the_dead);
}
