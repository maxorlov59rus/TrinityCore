// npc_caretaker_azkra190155 — каркас C++-скрипта TrinityCore (12.x)
// Кампания 169 «Берега Пробуждения»; ScriptName: npc_caretaker_azkra190155
// Привязки: существо 190155 Смотрительница Азкра
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_caretaker_azkra190155 : public CreatureScript
{
public:
    npc_caretaker_azkra190155() : CreatureScript("npc_caretaker_azkra190155") { }

    struct npc_caretaker_azkra190155AI : public ScriptedAI
    {
        explicit npc_caretaker_azkra190155AI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_caretaker_azkra190155AI(creature);
    }
};

void AddSC_npc_caretaker_azkra190155()
{
    new npc_caretaker_azkra190155();
}
