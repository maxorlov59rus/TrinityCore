/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */
#include "BrokenLegionCommon.h"

// instance_the_arcway (map 1516)

enum ARCData : uint32
{
    DATA_IVANYR = 0,
    DATA_CORSTILAX = 1,
    DATA_GENERAL_XAKAL = 2,
    DATA_NALTIRA = 3,
    DATA_ADVISOR_VANDROS = 4,
};

static uint32 const ARCEncounterCount = 5;

static ObjectData const ARCCreatureData[] =
{
    { 98203, DATA_IVANYR },
    { 98205, DATA_CORSTILAX },
    { 98206, DATA_GENERAL_XAKAL },
    { 98207, DATA_NALTIRA },
    { 98208, DATA_ADVISOR_VANDROS },
    { 0, 0 }
};

// 98203 - boss_ivanyr
struct boss_ivanyr : public BossAI
{
    boss_ivanyr(Creature* creature) : BossAI(creature, DATA_IVANYR) { }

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
                BL_CAST_TANK(196357);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(196392);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(196396);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 98205 - boss_corstilax
struct boss_corstilax : public BossAI
{
    boss_corstilax(Creature* creature) : BossAI(creature, DATA_CORSTILAX) { }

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
                BL_CAST_TANK(195362);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(195523);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(195791);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 98206 - boss_general_xakal
struct boss_general_xakal : public BossAI
{
    boss_general_xakal(Creature* creature) : BossAI(creature, DATA_GENERAL_XAKAL) { }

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
                BL_CAST_TANK(197579);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(197776);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(197810);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 98207 - boss_naltira
struct boss_naltira : public BossAI
{
    boss_naltira(Creature* creature) : BossAI(creature, DATA_NALTIRA) { }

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
                BL_CAST_TANK(199811);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(200024);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(200227);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 98208 - boss_advisor_vandros
struct boss_advisor_vandros : public BossAI
{
    boss_advisor_vandros(Creature* creature) : BossAI(creature, DATA_ADVISOR_VANDROS) { }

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
                BL_CAST_TANK(202974);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(203139);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(203176);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};


class instance_the_arcway : public InstanceMapScript
{
public:
    instance_the_arcway() : InstanceMapScript("instance_the_arcway", 1516) { }

    struct instance_the_arcway_InstanceMapScript : public InstanceScript
    {
        instance_the_arcway_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("ARC");
            SetBossNumber(ARCEncounterCount);
            LoadObjectData(ARCCreatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_the_arcway_InstanceMapScript(map);
    }
};

void AddSC_instance_the_arcway()
{
    new instance_the_arcway();
    RegisterCreatureAI(boss_ivanyr);
    RegisterCreatureAI(boss_corstilax);
    RegisterCreatureAI(boss_general_xakal);
    RegisterCreatureAI(boss_naltira);
    RegisterCreatureAI(boss_advisor_vandros);
}
