// npc_odyn — каркас C++-скрипта TrinityCore (12.x)
// Кампания 286 «Оплот воинов»; ScriptName: npc_odyn
// Привязки: существо 96469 Один
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_odyn : public CreatureScript
{
public:
    npc_odyn() : CreatureScript("npc_odyn") { }

    struct npc_odynAI : public ScriptedAI
    {
        explicit npc_odynAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_odynAI(creature);
    }
};

void AddSC_npc_odyn()
{
    new npc_odyn();
}
