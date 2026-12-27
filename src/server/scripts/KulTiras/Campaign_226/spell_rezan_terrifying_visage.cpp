// spell_rezan_terrifying_visage — каркас C++-скрипта TrinityCore (12.x)
// Кампания 226 «Battle for Azeroth»; ScriptName: spell_rezan_terrifying_visage
// Привязки: спелл 255371
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_rezan_terrifying_visage : public SpellScript
{
    PrepareSpellScript(spell_rezan_terrifying_visage);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rezan_terrifying_visage::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_rezan_terrifying_visage()
{
    RegisterSpellScript(spell_rezan_terrifying_visage);
}
