// npc_harandar_kassameh — каркас C++-скрипта TrinityCore (12.x)
// Кампания 270 «Midnight»; ScriptName: npc_harandar_kassameh
// Привязки: существо 238170 Зур'ашар Кассаме
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_harandar_kassameh : public CreatureScript
{
public:
    npc_harandar_kassameh() : CreatureScript("npc_harandar_kassameh") { }

    struct npc_harandar_kassamehAI : public ScriptedAI
    {
        explicit npc_harandar_kassamehAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_harandar_kassamehAI(creature);
    }
};

void AddSC_npc_harandar_kassameh()
{
    new npc_harandar_kassameh();
}
