// boss_warlord_parjesh — каркас C++-скрипта TrinityCore (12.x)
// Кампания 275 «Азсуна»; ScriptName: boss_warlord_parjesh
// Привязки: существо 91784 Полководец Паржеш
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class boss_warlord_parjesh : public CreatureScript
{
public:
    boss_warlord_parjesh() : CreatureScript("boss_warlord_parjesh") { }

    struct boss_warlord_parjeshAI : public ScriptedAI
    {
        explicit boss_warlord_parjeshAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_warlord_parjeshAI(creature);
    }
};

void AddSC_boss_warlord_parjesh()
{
    new boss_warlord_parjesh();
}
