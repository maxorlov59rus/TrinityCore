/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */
#include "BrokenLegionCommon.h"

// instance_cathedral_of_eternal_night (map 1677)

enum CENData : uint32
{
    DATA_AGRONOX = 0,
    DATA_THRASHBITE_THE_SCORNFUL = 1,
    DATA_DOMATRAX = 2,
    DATA_MEPHISTROTH = 3,
};

static uint32 const CENEncounterCount = 4;

static ObjectData const CENCreatureData[] =
{
    { 117193, DATA_AGRONOX },
    { 117194, DATA_THRASHBITE_THE_SCORNFUL },
    { 118804, DATA_DOMATRAX },
    { 120793, DATA_MEPHISTROTH },
    { 0, 0 }
};

// 117193 - boss_agronox
struct boss_agronox : public BossAI
{
    boss_agronox(Creature* creature) : BossAI(creature, DATA_AGRONOX) { }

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
                BL_CAST_TANK(235751);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(236524);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(236527);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 117194 - boss_thrashbite_the_scornful
struct boss_thrashbite_the_scornful : public BossAI
{
    boss_thrashbite_the_scornful(Creature* creature) : BossAI(creature, DATA_THRASHBITE_THE_SCORNFUL) { }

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
                BL_CAST_TANK(237276);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(237726);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(237891);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 118804 - boss_domatrax
struct boss_domatrax : public BossAI
{
    boss_domatrax(Creature* creature) : BossAI(creature, DATA_DOMATRAX) { }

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
                BL_CAST_TANK(209858);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(234107);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(236543);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 120793 - boss_mephistroth
struct boss_mephistroth : public BossAI
{
    boss_mephistroth(Creature* creature) : BossAI(creature, DATA_MEPHISTROTH) { }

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
                BL_CAST_TANK(233155);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(233196);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(233206);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};


class instance_cathedral_of_eternal_night : public InstanceMapScript
{
public:
    instance_cathedral_of_eternal_night() : InstanceMapScript("instance_cathedral_of_eternal_night", 1677) { }

    struct instance_cathedral_of_eternal_night_InstanceMapScript : public InstanceScript
    {
        instance_cathedral_of_eternal_night_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("CEN");
            SetBossNumber(CENEncounterCount);
            LoadObjectData(CENCreatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_cathedral_of_eternal_night_InstanceMapScript(map);
    }
};

void AddSC_instance_cathedral_of_eternal_night()
{
    new instance_cathedral_of_eternal_night();
    RegisterCreatureAI(boss_agronox);
    RegisterCreatureAI(boss_thrashbite_the_scornful);
    RegisterCreatureAI(boss_domatrax);
    RegisterCreatureAI(boss_mephistroth);
}
