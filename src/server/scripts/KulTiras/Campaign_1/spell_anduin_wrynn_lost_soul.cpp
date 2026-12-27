// spell_anduin_wrynn_lost_soul — каркас C++-скрипта TrinityCore (12.x)
// Кампания 1 «Военная кампания»; ScriptName: spell_anduin_wrynn_lost_soul
// Привязки: спелл 362055
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_anduin_wrynn_lost_soul : public SpellScript
{
    PrepareSpellScript(spell_anduin_wrynn_lost_soul);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_anduin_wrynn_lost_soul::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_anduin_wrynn_lost_soul()
{
    RegisterSpellScript(spell_anduin_wrynn_lost_soul);
}
