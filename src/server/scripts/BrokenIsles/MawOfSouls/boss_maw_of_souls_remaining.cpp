/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */
#include "BrokenLegionCommon.h"
#include "maw_of_souls.h"

// 96754 - boss_harbaron
struct boss_harbaron : public BossAI
{
    boss_harbaron(Creature* creature) : BossAI(creature, DATA_HARBARON) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(194216);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(194231);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(194232);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 96759 - boss_helya
struct boss_helya : public BossAI
{
    boss_helya(Creature* creature) : BossAI(creature, DATA_HELYA) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(196947);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(197117);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(197262);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_maw_of_souls_remaining()
{
    RegisterCreatureAI(boss_harbaron);
    RegisterCreatureAI(boss_helya);
}
