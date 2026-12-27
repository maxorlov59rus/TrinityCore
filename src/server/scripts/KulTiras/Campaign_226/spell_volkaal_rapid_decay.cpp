// spell_volkaal_rapid_decay — каркас C++-скрипта TrinityCore (12.x)
// Кампания 226 «Battle for Azeroth»; ScriptName: spell_volkaal_rapid_decay
// Привязки: спелл 250241
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_volkaal_rapid_decay : public SpellScript
{
    PrepareSpellScript(spell_volkaal_rapid_decay);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_volkaal_rapid_decay::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_volkaal_rapid_decay()
{
    RegisterSpellScript(spell_volkaal_rapid_decay);
}
