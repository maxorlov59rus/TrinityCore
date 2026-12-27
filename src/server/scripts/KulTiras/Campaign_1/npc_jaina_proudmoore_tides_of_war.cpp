// npc_jaina_proudmoore_tides_of_war — каркас C++-скрипта TrinityCore (12.x)
// Кампания 1 «Военная кампания»; ScriptName: npc_jaina_proudmoore_tides_of_war
// Привязки: существо 120590 Леди Джайна Праудмур
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_jaina_proudmoore_tides_of_war : public CreatureScript
{
public:
    npc_jaina_proudmoore_tides_of_war() : CreatureScript("npc_jaina_proudmoore_tides_of_war") { }

    struct npc_jaina_proudmoore_tides_of_warAI : public ScriptedAI
    {
        explicit npc_jaina_proudmoore_tides_of_warAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_jaina_proudmoore_tides_of_warAI(creature);
    }
};

void AddSC_npc_jaina_proudmoore_tides_of_war()
{
    new npc_jaina_proudmoore_tides_of_war();
}
