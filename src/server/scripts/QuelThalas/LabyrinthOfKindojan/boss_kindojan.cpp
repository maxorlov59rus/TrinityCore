#include "EventMap.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

enum KindojanSpells : uint32
{
    SPELL_MOJO_ERUPTION = 1300491,
    SPELL_HASHEY_COMMAND = 1298656,
    SPELL_WHIRLING_AXES = 1301203,
    SPELL_CRUSHING_BLOW = 1299117,
    SPELL_AKILZON_STORM = 1300374,
    SPELL_SHADOW_GAMBIT = 1304837,
    SPELL_BEAR_FRENZY = 1304641,
    SPELL_CLEANSING_FLAME = 1299201
};

enum KindojanEvents : uint32
{
    EVENT_MOJO_ERUPTION = 1,
    EVENT_HASHEY_COMMAND,
    EVENT_WHIRLING_AXES,
    EVENT_CRUSHING_BLOW,
    EVENT_INTERMISSION_START,
    EVENT_LOA_ABILITY
};

class boss_kindojan : public CreatureScript
{
public:
    boss_kindojan() : CreatureScript("boss_kindojan") { }

    struct boss_kindojanAI : public ScriptedAI
    {
        boss_kindojanAI(Creature* creature) : ScriptedAI(creature), _intermission(false), _loaStep(0) { }

        void Reset() override
        {
            events.Reset();
            _intermission = false;
            _loaStep = 0;
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_MOJO_ERUPTION, 5000ms);
            events.ScheduleEvent(EVENT_HASHEY_COMMAND, 15000ms);
            events.ScheduleEvent(EVENT_WHIRLING_AXES, 10000ms);
            events.ScheduleEvent(EVENT_CRUSHING_BLOW, 22000ms);
            events.ScheduleEvent(EVENT_INTERMISSION_START, 90000ms);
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
                    case EVENT_MOJO_ERUPTION:
                        DoCastVictim(SPELL_MOJO_ERUPTION);
                        events.Repeat(_intermission ? 18000ms : 12000ms);
                        break;
                    case EVENT_HASHEY_COMMAND:
                        DoCastVictim(SPELL_HASHEY_COMMAND);
                        events.Repeat(25000ms);
                        break;
                    case EVENT_WHIRLING_AXES:
                        DoCastVictim(SPELL_WHIRLING_AXES);
                        events.Repeat(18000ms);
                        break;
                    case EVENT_CRUSHING_BLOW:
                        DoCastVictim(SPELL_CRUSHING_BLOW);
                        events.Repeat(30000ms);
                        break;
                    case EVENT_INTERMISSION_START:
                        _intermission = true;
                        _loaStep = 0;
                        events.CancelEvent(EVENT_MOJO_ERUPTION);
                        events.CancelEvent(EVENT_HASHEY_COMMAND);
                        events.CancelEvent(EVENT_WHIRLING_AXES);
                        events.CancelEvent(EVENT_CRUSHING_BLOW);
                        events.ScheduleEvent(EVENT_LOA_ABILITY, 1000ms);
                        break;
                    case EVENT_LOA_ABILITY:
                        switch (_loaStep++)
                        {
                            case 0:
                                DoCastVictim(SPELL_AKILZON_STORM);
                                break;
                            case 1:
                                DoCastVictim(SPELL_SHADOW_GAMBIT);
                                break;
                            case 2:
                                DoCastVictim(SPELL_BEAR_FRENZY);
                                break;
                            case 3:
                                DoCastVictim(SPELL_CLEANSING_FLAME);
                                break;
                            default:
                                break;
                        }
                        if (_loaStep < 4)
                            events.ScheduleEvent(EVENT_LOA_ABILITY, 6000ms);
                        else
                        {
                            _intermission = false;
                            events.ScheduleEvent(EVENT_MOJO_ERUPTION, 5000ms);
                            events.ScheduleEvent(EVENT_HASHEY_COMMAND, 10000ms);
                            events.ScheduleEvent(EVENT_WHIRLING_AXES, 8000ms);
                            events.ScheduleEvent(EVENT_CRUSHING_BLOW, 15000ms);
                        }
                        break;
                    default:
                        break;
                }
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
        bool _intermission;
        uint8 _loaStep;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_kindojanAI(creature);
    }
};

void AddSC_boss_kindojan()
{
    new boss_kindojan();
}
