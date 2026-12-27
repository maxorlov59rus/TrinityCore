// npc_suns_ember — каркас C++-скрипта TrinityCore (12.x)
// Кампания 270 «Midnight»; ScriptName: npc_suns_ember
// Привязки: существо 252627 Солнечный уголь
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_suns_ember : public CreatureScript
{
public:
    npc_suns_ember() : CreatureScript("npc_suns_ember") { }

    struct npc_suns_emberAI : public ScriptedAI
    {
        explicit npc_suns_emberAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_suns_emberAI(creature);
    }
};

void AddSC_npc_suns_ember()
{
    new npc_suns_ember();
}
