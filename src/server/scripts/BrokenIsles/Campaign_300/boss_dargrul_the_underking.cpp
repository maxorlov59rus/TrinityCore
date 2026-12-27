// boss_dargrul_the_underking — каркас C++-скрипта TrinityCore (12.x)
// Кампания 300 «Оплот друидов»; ScriptName: boss_dargrul_the_underking
// Привязки: существо 91007 Даргрул
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class boss_dargrul_the_underking : public CreatureScript
{
public:
    boss_dargrul_the_underking() : CreatureScript("boss_dargrul_the_underking") { }

    struct boss_dargrul_the_underkingAI : public ScriptedAI
    {
        explicit boss_dargrul_the_underkingAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_dargrul_the_underkingAI(creature);
    }
};

void AddSC_boss_dargrul_the_underking()
{
    new boss_dargrul_the_underking();
}
