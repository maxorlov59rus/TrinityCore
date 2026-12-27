// npc_cyrus_crestfall_old_knight — каркас C++-скрипта TrinityCore (12.x)
// Кампания 1 «Военная кампания»; ScriptName: npc_cyrus_crestfall_old_knight
// Привязки: существо 122370 Сайрус Крестфол
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_cyrus_crestfall_old_knight : public CreatureScript
{
public:
    npc_cyrus_crestfall_old_knight() : CreatureScript("npc_cyrus_crestfall_old_knight") { }

    struct npc_cyrus_crestfall_old_knightAI : public ScriptedAI
    {
        explicit npc_cyrus_crestfall_old_knightAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_cyrus_crestfall_old_knightAI(creature);
    }
};

void AddSC_npc_cyrus_crestfall_old_knight()
{
    new npc_cyrus_crestfall_old_knight();
}
