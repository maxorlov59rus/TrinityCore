#include "EventMap.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

enum DenzaraSpells : uint32
{
    SPELL_CALL_OF_DEATH = 1292001,
    SPELL_GHOULISH_GLOBULES = 1292023,
    SPELL_STORM_OF_TORMENT = 1292178,
    SPELL_DENZARA_DEATH = 1314757
};

enum DenzaraEvents : uint32
{
    EVENT_CALL_OF_DEATH = 1,
    EVENT_GHOULISH_GLOBULES,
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
                    case EVENT_STORM_OF_TORMENT:
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0))
                            DoCast(target, SPELL_STORM_OF_TORMENT);
                        events.Repeat(26000ms);
                        break;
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
