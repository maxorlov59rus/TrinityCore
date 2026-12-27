// boss_wrath_of_azshara — каркас C++-скрипта TrinityCore (12.x)
// Кампания 275 «Азсуна»; ScriptName: boss_wrath_of_azshara
// Привязки: существо 96028 Гнев Азшары
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class boss_wrath_of_azshara : public CreatureScript
{
public:
    boss_wrath_of_azshara() : CreatureScript("boss_wrath_of_azshara") { }

    struct boss_wrath_of_azsharaAI : public ScriptedAI
    {
        explicit boss_wrath_of_azsharaAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_wrath_of_azsharaAI(creature);
    }
};

void AddSC_boss_wrath_of_azshara()
{
    new boss_wrath_of_azshara();
}
