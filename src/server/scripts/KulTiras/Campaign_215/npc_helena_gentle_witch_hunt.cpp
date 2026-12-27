// npc_helena_gentle_witch_hunt — каркас C++-скрипта TrinityCore (12.x)
// Кампания 215 «Battle for Azeroth»; ScriptName: npc_helena_gentle_witch_hunt
// Привязки: существо 124953 Хелена Джентл
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_helena_gentle_witch_hunt : public CreatureScript
{
public:
    npc_helena_gentle_witch_hunt() : CreatureScript("npc_helena_gentle_witch_hunt") { }

    struct npc_helena_gentle_witch_huntAI : public ScriptedAI
    {
        explicit npc_helena_gentle_witch_huntAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_helena_gentle_witch_huntAI(creature);
    }
};

void AddSC_npc_helena_gentle_witch_hunt()
{
    new npc_helena_gentle_witch_hunt();
}
