#include "EventMap.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

#include <cstdlib>
#include <vector>

namespace
{
constexpr uint32 EVENT_CAST = 1;
}

class npc_labyrinth_of_kindojan_boss : public CreatureScript
{
public:
    npc_labyrinth_of_kindojan_boss() : CreatureScript("npc_labyrinth_of_kindojan_boss") { }

    struct npc_labyrinth_of_kindojan_bossAI : public ScriptedAI
    {
        explicit npc_labyrinth_of_kindojan_bossAI(Creature* creature) : ScriptedAI(creature)
        {
            switch (me->GetEntry())
            {
                case 264183: // Jun'ala
                    _spells = { 1289267, 1291717, 1291903, 1292001, 1292020, 1292023 };
                    break;
                case 262930: // Sha'Kuro
                    _spells = { 1288806, 1288948, 1289267, 1289269, 1289330 };
                    break;
                default:
                    break;
            }
        }

        void Reset() override
        {
            _events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            if (!_spells.empty())
                _events.ScheduleEvent(EVENT_CAST, 4000ms);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            _events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            while (uint32 eventId = _events.ExecuteEvent())
            {
                if (eventId == EVENT_CAST && !_spells.empty())
                {
                    DoCastVictim(_spells[std::rand() % _spells.size()]);
                    _events.ScheduleEvent(EVENT_CAST, 5000ms + Milliseconds(std::rand() % 5000));
                }
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        EventMap _events;
        std::vector<uint32> _spells;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_labyrinth_of_kindojan_bossAI(creature);
    }
};

void AddSC_labyrinth_of_kindojan_bosses()
{
    new npc_labyrinth_of_kindojan_boss();
}
