// npc_lady_liadrin_sunwell — каркас C++-скрипта TrinityCore (12.x)
// Кампания 270 «Midnight»; ScriptName: npc_lady_liadrin_sunwell
// Привязки: существо 241068 Леди Лиадрин
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_lady_liadrin_sunwell : public CreatureScript
{
public:
    npc_lady_liadrin_sunwell() : CreatureScript("npc_lady_liadrin_sunwell") { }

    struct npc_lady_liadrin_sunwellAI : public ScriptedAI
    {
        explicit npc_lady_liadrin_sunwellAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_lady_liadrin_sunwellAI(creature);
    }
};

void AddSC_npc_lady_liadrin_sunwell()
{
    new npc_lady_liadrin_sunwell();
}
