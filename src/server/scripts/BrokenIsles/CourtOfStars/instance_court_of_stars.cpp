/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */
#include "BrokenLegionCommon.h"

// instance_court_of_stars (map 1571)

enum COSData : uint32
{
    DATA_PATROL_CAPTAIN_GERDO = 0,
    DATA_TALIXAE_FLAMEWREATH = 1,
    DATA_ADVISOR_MELANDRUS = 2,
};

static uint32 const COSEncounterCount = 3;

static ObjectData const COSCreatureData[] =
{
    { 104215, DATA_PATROL_CAPTAIN_GERDO },
    { 104217, DATA_TALIXAE_FLAMEWREATH },
    { 104218, DATA_ADVISOR_MELANDRUS },
    { 0, 0 }
};

// 104215 - boss_patrol_captain_gerdo
struct boss_patrol_captain_gerdo : public BossAI
{
    boss_patrol_captain_gerdo(Creature* creature) : BossAI(creature, DATA_PATROL_CAPTAIN_GERDO) { }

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
                BL_CAST_TANK(206574);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(207278);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(207806);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 104217 - boss_talixae_flamewreath
struct boss_talixae_flamewreath : public BossAI
{
    boss_talixae_flamewreath(Creature* creature) : BossAI(creature, DATA_TALIXAE_FLAMEWREATH) { }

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
                BL_CAST_TANK(207881);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(207906);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(208165);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 104218 - boss_advisor_melandrus
struct boss_advisor_melandrus : public BossAI
{
    boss_advisor_melandrus(Creature* creature) : BossAI(creature, DATA_ADVISOR_MELANDRUS) { }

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
                BL_CAST_TANK(209602);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(209628);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(209676);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};


class instance_court_of_stars : public InstanceMapScript
{
public:
    instance_court_of_stars() : InstanceMapScript("instance_court_of_stars", 1571) { }

    struct instance_court_of_stars_InstanceMapScript : public InstanceScript
    {
        instance_court_of_stars_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("COS");
            SetBossNumber(COSEncounterCount);
            LoadObjectData(COSCreatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_court_of_stars_InstanceMapScript(map);
    }
};

void AddSC_instance_court_of_stars()
{
    new instance_court_of_stars();
    RegisterCreatureAI(boss_patrol_captain_gerdo);
    RegisterCreatureAI(boss_talixae_flamewreath);
    RegisterCreatureAI(boss_advisor_melandrus);
}
