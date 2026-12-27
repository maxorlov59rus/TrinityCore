// boss_odyn_hov — каркас C++-скрипта TrinityCore (12.x)
// Кампания 280 «Штормхейм»; ScriptName: boss_odyn_hov
// Привязки: существо 95676 Один
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class boss_odyn_hov : public CreatureScript
{
public:
    boss_odyn_hov() : CreatureScript("boss_odyn_hov") { }

    struct boss_odyn_hovAI : public ScriptedAI
    {
        explicit boss_odyn_hovAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_odyn_hovAI(creature);
    }
};

void AddSC_boss_odyn_hov()
{
    new boss_odyn_hov();
}
