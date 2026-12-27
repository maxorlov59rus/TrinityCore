// npc_7th_legion_magus_sanctum_of_the_sages — каркас C++-скрипта TrinityCore (12.x)
// Кампания 1 «Военная кампания»; ScriptName: npc_7th_legion_magus_sanctum_of_the_sages
// Привязки: существо 137066 Маг 7-го легиона
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_7th_legion_magus_sanctum_of_the_sages : public CreatureScript
{
public:
    npc_7th_legion_magus_sanctum_of_the_sages() : CreatureScript("npc_7th_legion_magus_sanctum_of_the_sages") { }

    struct npc_7th_legion_magus_sanctum_of_the_sagesAI : public ScriptedAI
    {
        explicit npc_7th_legion_magus_sanctum_of_the_sagesAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_7th_legion_magus_sanctum_of_the_sagesAI(creature);
    }
};

void AddSC_npc_7th_legion_magus_sanctum_of_the_sages()
{
    new npc_7th_legion_magus_sanctum_of_the_sages();
}
