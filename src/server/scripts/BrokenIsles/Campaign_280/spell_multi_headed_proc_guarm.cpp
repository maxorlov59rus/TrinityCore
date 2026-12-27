// spell_multi_headed_proc_guarm — каркас C++-скрипта TrinityCore (12.x)
// Кампания 280 «Штормхейм»; ScriptName: spell_multi_headed_proc_guarm
// Привязки: спелл 227512
// TODO: реализовать механику заклинания.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "SpellScript.h"

class spell_multi_headed_proc_guarm : public SpellScript
{
    PrepareSpellScript(spell_multi_headed_proc_guarm);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // TODO
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_multi_headed_proc_guarm::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_spell_multi_headed_proc_guarm()
{
    RegisterSpellScript(spell_multi_headed_proc_guarm);
}
