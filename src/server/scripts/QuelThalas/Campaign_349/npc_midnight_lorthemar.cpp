// npc_midnight_lorthemar — каркас C++-скрипта TrinityCore (12.x)
// Кампания 349 «Обещание завтрашнего дня»; ScriptName: npc_midnight_lorthemar
// Привязки: существо 16802 Лор'темар Терон
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_midnight_lorthemar : public CreatureScript
{
public:
    npc_midnight_lorthemar() : CreatureScript("npc_midnight_lorthemar") { }

    struct npc_midnight_lorthemarAI : public ScriptedAI
    {
        explicit npc_midnight_lorthemarAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_midnight_lorthemarAI(creature);
    }
};

void AddSC_npc_midnight_lorthemar()
{
    new npc_midnight_lorthemar();
}
