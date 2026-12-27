// npc_harandar_orweyna — каркас C++-скрипта TrinityCore (12.x)
// Кампания 270 «Midnight»; ScriptName: npc_harandar_orweyna
// Привязки: существо 239522 Орвейна
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_harandar_orweyna : public CreatureScript
{
public:
    npc_harandar_orweyna() : CreatureScript("npc_harandar_orweyna") { }

    struct npc_harandar_orweynaAI : public ScriptedAI
    {
        explicit npc_harandar_orweynaAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_harandar_orweynaAI(creature);
    }
};

void AddSC_npc_harandar_orweyna()
{
    new npc_harandar_orweyna();
}
