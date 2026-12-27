// npc_highlord_darion_mograine_165918 — каркас C++-скрипта TrinityCore (12.x)
// Кампания 125 «Кампания Темных Земель»; ScriptName: npc_highlord_darion_mograine_165918
// Привязки: существо 165918 Верховный лорд Дарион Могрейн
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_highlord_darion_mograine_165918 : public CreatureScript
{
public:
    npc_highlord_darion_mograine_165918() : CreatureScript("npc_highlord_darion_mograine_165918") { }

    struct npc_highlord_darion_mograine_165918AI : public ScriptedAI
    {
        explicit npc_highlord_darion_mograine_165918AI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_highlord_darion_mograine_165918AI(creature);
    }
};

void AddSC_npc_highlord_darion_mograine_165918()
{
    new npc_highlord_darion_mograine_165918();
}
