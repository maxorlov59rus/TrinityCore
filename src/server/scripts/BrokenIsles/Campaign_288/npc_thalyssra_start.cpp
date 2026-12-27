// npc_thalyssra_start — каркас C++-скрипта TrinityCore (12.x)
// Кампания 288 «Помраченные»; ScriptName: npc_thalyssra_start
// Привязки: существо 97140 Первая чародейка Талисра
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_thalyssra_start : public CreatureScript
{
public:
    npc_thalyssra_start() : CreatureScript("npc_thalyssra_start") { }

    struct npc_thalyssra_startAI : public ScriptedAI
    {
        explicit npc_thalyssra_startAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_thalyssra_startAI(creature);
    }
};

void AddSC_npc_thalyssra_start()
{
    new npc_thalyssra_start();
}
