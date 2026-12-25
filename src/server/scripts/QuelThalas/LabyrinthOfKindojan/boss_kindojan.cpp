#include "EventMap.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

#include <cstdlib>

enum KindojanSpells : uint32
{
    SPELL_MOJO_ERUPTION = 1300491,
    SPELL_HASHEY_COMMAND = 1298656,
    SPELL_WHIRLING_AXES = 1301203,
    SPELL_CRUSHING_BLOW = 1299117,
    SPELL_AKILZON_STORM = 1300374,
    SPELL_SHADOW_GAMBIT = 1304837,
    SPELL_BEAR_FRENZY = 1304641,
    SPELL_CLEANSING_FLAME = 1299201,
    SPELL_DISGRACEFUL_DISPLAY = 1303494,
    SPELL_ERRATIC_MOJO = 1300767,
    SPELL_PHALANX_CHARGE = 1298834,
    SPELL_AMANI_AEGIS = 1301394
};

enum KindojanEvents : uint32
{
    EVENT_MOJO_ERUPTION = 1,
    EVENT_HASHEY_COMMAND,
    EVENT_WHIRLING_AXES,
    EVENT_CRUSHING_BLOW,
    EVENT_ERRATIC_MOJO,
    EVENT_PHALANX_CHARGE,
    EVENT_AMANI_AEGIS,
    EVENT_DISGRACEFUL_DISPLAY,
    EVENT_INTERMISSION_START,
    EVENT_LOA_ABILITY,
    EVENT_ENRAGE
};

enum KindojanNpcs : uint32
{
    NPC_AMANI_HEADHUNTER = 267443,
    NPC_AMANI_JUGGERNAUT = 267520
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
            ShuffleLoaOrder();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_MOJO_ERUPTION, 5000ms);
            events.ScheduleEvent(EVENT_HASHEY_COMMAND, 15000ms);
            events.ScheduleEvent(EVENT_WHIRLING_AXES, 10000ms);
            events.ScheduleEvent(EVENT_CRUSHING_BLOW, 22000ms);
            events.ScheduleEvent(EVENT_ERRATIC_MOJO, 18000ms);
            events.ScheduleEvent(EVENT_PHALANX_CHARGE, 28000ms);
            events.ScheduleEvent(EVENT_AMANI_AEGIS, 35000ms);
            events.ScheduleEvent(EVENT_INTERMISSION_START, 90000ms);
            events.ScheduleEvent(EVENT_ENRAGE, 600000ms);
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
                        SummonAdds(NPC_AMANI_HEADHUNTER, 4);
                        events.Repeat(25000ms);
                        break;
                    case EVENT_WHIRLING_AXES:
                        DoCastVictim(SPELL_WHIRLING_AXES);
                        events.Repeat(18000ms);
                        break;
                    case EVENT_CRUSHING_BLOW:
                        DoCastVictim(SPELL_CRUSHING_BLOW);
                        SummonAdds(NPC_AMANI_JUGGERNAUT, 1);
                        events.Repeat(30000ms);
                        break;
                    case EVENT_ERRATIC_MOJO:
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0))
                            DoCast(target, SPELL_ERRATIC_MOJO);
                        events.Repeat(22000ms);
                        break;
                    case EVENT_PHALANX_CHARGE:
                        DoCastVictim(SPELL_PHALANX_CHARGE);
                        events.Repeat(32000ms);
                        break;
                    case EVENT_AMANI_AEGIS:
                        DoCastSelf(SPELL_AMANI_AEGIS);
                        events.Repeat(45000ms);
                        break;
                    case EVENT_DISGRACEFUL_DISPLAY:
                        DoCastVictim(SPELL_DISGRACEFUL_DISPLAY);
                        break;
                    case EVENT_INTERMISSION_START:
                        _intermission = true;
                        _loaStep = 0;
                        events.CancelEvent(EVENT_MOJO_ERUPTION);
                        events.CancelEvent(EVENT_HASHEY_COMMAND);
                        events.CancelEvent(EVENT_WHIRLING_AXES);
                        events.CancelEvent(EVENT_CRUSHING_BLOW);
                        events.CancelEvent(EVENT_ERRATIC_MOJO);
                        events.CancelEvent(EVENT_PHALANX_CHARGE);
                        events.CancelEvent(EVENT_AMANI_AEGIS);
                        ShuffleLoaOrder();
                        events.ScheduleEvent(EVENT_LOA_ABILITY, 1000ms);
                        break;
                    case EVENT_LOA_ABILITY:
                        switch (_loaOrder[_loaStep])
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
                        if (++_loaStep < 4)
                            events.ScheduleEvent(EVENT_LOA_ABILITY, 6000ms);
                        else
                        {
                            _intermission = false;
                            events.ScheduleEvent(EVENT_MOJO_ERUPTION, 5000ms);
                            events.ScheduleEvent(EVENT_HASHEY_COMMAND, 10000ms);
                            events.ScheduleEvent(EVENT_WHIRLING_AXES, 8000ms);
                            events.ScheduleEvent(EVENT_CRUSHING_BLOW, 15000ms);
                            events.ScheduleEvent(EVENT_ERRATIC_MOJO, 12000ms);
                            events.ScheduleEvent(EVENT_PHALANX_CHARGE, 18000ms);
                            events.ScheduleEvent(EVENT_AMANI_AEGIS, 25000ms);
                        }
                        break;
                    case EVENT_ENRAGE:
                        me->SetSpeedRate(MOVE_RUN, 1.35f);
                        DoCastSelf(SPELL_BEAR_FRENZY, true);
                        break;
                    default:
                        break;
                }
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        void ShuffleLoaOrder()
        {
            for (uint8 i = 0; i < 4; ++i)
                _loaOrder[i] = i;

            for (uint8 i = 3; i > 0; --i)
            {
                uint8 j = uint8(std::rand() % (i + 1));
                uint8 tmp = _loaOrder[i];
                _loaOrder[i] = _loaOrder[j];
                _loaOrder[j] = tmp;
            }
        }

        void SummonAdds(uint32 entry, uint8 count)
        {
            for (uint8 i = 0; i < count; ++i)
            {
                float angle = (float(i) * 2.0f * 3.14159265f) / float(count);
                float x = me->GetPositionX() + std::cos(angle) * 8.0f;
                float y = me->GetPositionY() + std::sin(angle) * 8.0f;
                me->SummonCreature(entry, Position(x, y, me->GetPositionZ(), me->GetOrientation()));
            }
        }

        EventMap events;
        bool _intermission;
        uint8 _loaStep;
        uint8 _loaOrder[4];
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
