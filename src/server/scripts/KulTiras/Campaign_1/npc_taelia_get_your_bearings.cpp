// npc_taelia_get_your_bearings — каркас C++-скрипта TrinityCore (12.x)
// Кампания 1 «Военная кампания»; ScriptName: npc_taelia_get_your_bearings
// Привязки: существо 124630 Кул-тирасская стражница
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_taelia_get_your_bearings : public CreatureScript
{
public:
    npc_taelia_get_your_bearings() : CreatureScript("npc_taelia_get_your_bearings") { }

    struct npc_taelia_get_your_bearingsAI : public ScriptedAI
    {
        explicit npc_taelia_get_your_bearingsAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_taelia_get_your_bearingsAI(creature);
    }
};

void AddSC_npc_taelia_get_your_bearings()
{
    new npc_taelia_get_your_bearings();
}
