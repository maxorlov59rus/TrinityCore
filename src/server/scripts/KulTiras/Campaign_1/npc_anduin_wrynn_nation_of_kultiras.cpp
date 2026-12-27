// npc_anduin_wrynn_nation_of_kultiras — каркас C++-скрипта TrinityCore (12.x)
// Кампания 1 «Военная кампания»; ScriptName: npc_anduin_wrynn_nation_of_kultiras
// Привязки: существо 120756 Андуин Ринн
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_anduin_wrynn_nation_of_kultiras : public CreatureScript
{
public:
    npc_anduin_wrynn_nation_of_kultiras() : CreatureScript("npc_anduin_wrynn_nation_of_kultiras") { }

    struct npc_anduin_wrynn_nation_of_kultirasAI : public ScriptedAI
    {
        explicit npc_anduin_wrynn_nation_of_kultirasAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_anduin_wrynn_nation_of_kultirasAI(creature);
    }
};

void AddSC_npc_anduin_wrynn_nation_of_kultiras()
{
    new npc_anduin_wrynn_nation_of_kultiras();
}
