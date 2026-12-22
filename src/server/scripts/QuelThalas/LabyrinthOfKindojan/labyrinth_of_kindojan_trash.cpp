#include "EventMap.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

enum AmaniTrashSpells : uint32
{
    SPELL_WHIRLING_AXES = 1298765,
    SPELL_CHARGE = 1298834,
    SPELL_AMANI_AEGIS = 1301380,
    SPELL_CRUSHING_BLOW = 1299117
};

enum AmaniTrashEvents : uint32
{
    EVENT_WHIRLING_AXES = 1,
    EVENT_JUGGERNAUT_CHARGE,
    EVENT_AMANI_AEGIS
};

class npc_amani_headhunter : public CreatureScript
{
public:
    npc_amani_headhunter() : CreatureScript("npc_amani_headhunter") { }

    struct npc_amani_headhunterAI : public ScriptedAI
    {
        explicit npc_amani_headhunterAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_WHIRLING_AXES, 5000ms);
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
                if (eventId == EVENT_WHIRLING_AXES)
                {
                    DoCastVictim(SPELL_WHIRLING_AXES);
                    events.Repeat(12000ms);
                }
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_amani_headhunterAI(creature);
    }
};

class npc_amani_juggernaut : public CreatureScript
{
public:
    npc_amani_juggernaut() : CreatureScript("npc_amani_juggernaut") { }

    struct npc_amani_juggernautAI : public ScriptedAI
    {
        explicit npc_amani_juggernautAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            DoCastSelf(SPELL_AMANI_AEGIS);
            events.ScheduleEvent(EVENT_JUGGERNAUT_CHARGE, 6000ms);
            events.ScheduleEvent(EVENT_AMANI_AEGIS, 25000ms);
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
                    case EVENT_JUGGERNAUT_CHARGE:
                        if (Unit* victim = me->GetVictim())
                            if (me->GetDistance(victim) > 6.0f)
                                DoCastVictim(SPELL_CHARGE);
                        events.Repeat(18000ms);
                        break;
                    case EVENT_AMANI_AEGIS:
                        DoCastSelf(SPELL_AMANI_AEGIS);
                        events.Repeat(30000ms);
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
        return new npc_amani_juggernautAI(creature);
    }
};

void AddSC_labyrinth_of_kindojan_trash()
{
    new npc_amani_headhunter();
    new npc_amani_juggernaut();
}
