// npc_midnight_alleria — каркас C++-скрипта TrinityCore (12.x)
// Кампания 284 «Война Света и Тьмы»; ScriptName: npc_midnight_alleria
// Привязки: существо 239826 Аллерия Ветрокрылая
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_midnight_alleria : public CreatureScript
{
public:
    npc_midnight_alleria() : CreatureScript("npc_midnight_alleria") { }

    struct npc_midnight_alleriaAI : public ScriptedAI
    {
        explicit npc_midnight_alleriaAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_midnight_alleriaAI(creature);
    }
};

void AddSC_npc_midnight_alleria()
{
    new npc_midnight_alleria();
}
