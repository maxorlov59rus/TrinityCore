#include "EventMap.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

#include <cstdlib>

enum DenzaraSpells : uint32
{
    SPELL_CALL_OF_DEATH = 1292001,
    SPELL_GHOULISH_GLOBULES = 1292023,
    SPELL_GHOULISH_GLOBULE_VISUAL = 1292020,
    SPELL_STORM_OF_TORMENT = 1292178,
    SPELL_STORM_VARIANT_A = 1292128,
    SPELL_STORM_VARIANT_B = 1292130,
    SPELL_STORM_VARIANT_C = 1292146,
    SPELL_DENZARA_DEATH = 1314757
};

enum DenzaraEvents : uint32
{
    EVENT_CALL_OF_DEATH = 1,
    EVENT_GHOULISH_GLOBULES,
    EVENT_GLOBULE_VISUAL,
    EVENT_STORM_OF_TORMENT
};

class boss_denzara : public CreatureScript
{
public:
    boss_denzara() : CreatureScript("boss_denzara") { }

    struct boss_denzaraAI : public ScriptedAI
    {
        explicit boss_denzaraAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_CALL_OF_DEATH, 6000ms);
            events.ScheduleEvent(EVENT_GHOULISH_GLOBULES, 9000ms);
            events.ScheduleEvent(EVENT_GLOBULE_VISUAL, 12000ms);
            events.ScheduleEvent(EVENT_STORM_OF_TORMENT, 18000ms);
        }

        void JustDied(Unit* /*killer*/) override
        {
            DoCastSelf(SPELL_DENZARA_DEATH, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_CALL_OF_DEATH:
                        DoCastVictim(SPELL_CALL_OF_DEATH);
                        events.Repeat(20000ms);
                        break;
                    case EVENT_GHOULISH_GLOBULES:
                        DoCastVictim(SPELL_GHOULISH_GLOBULES);
                        events.Repeat(18000ms);
                        break;
                    case EVENT_GLOBULE_VISUAL:
                        DoCastSelf(SPELL_GHOULISH_GLOBULE_VISUAL);
                        events.Repeat(24000ms);
                        break;
                    case EVENT_STORM_OF_TORMENT:
                    {
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0))
                        {
                            uint32 spell = SPELL_STORM_OF_TORMENT;
                            switch (std::rand() % 4)
                            {
                                case 1: spell = SPELL_STORM_VARIANT_A; break;
                                case 2: spell = SPELL_STORM_VARIANT_B; break;
                                case 3: spell = SPELL_STORM_VARIANT_C; break;
                                default: break;
                            }
                            DoCast(target, spell);
                        }
                        events.Repeat(26000ms);
                        break;
                    }
                    default:
                        break;
                }
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_denzaraAI(creature);
    }
};

void AddSC_boss_denzara()
{
    new boss_denzara();
}
