/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */
#include "BrokenLegionCommon.h"

// instance_seat_of_the_triumvirate (map 1753)

enum SOTData : uint32
{
    DATA_ZURAAL_THE_ASCENDED = 0,
    DATA_SAPRISH = 1,
    DATA_VICEROY_NEZHAR = 2,
    DATA_LURA = 3,
};

static uint32 const SOTEncounterCount = 4;

static ObjectData const SOTCreatureData[] =
{
    { 122313, DATA_ZURAAL_THE_ASCENDED },
    { 122316, DATA_SAPRISH },
    { 122056, DATA_VICEROY_NEZHAR },
    { 124729, DATA_LURA },
    { 0, 0 }
};

// 122313 - boss_zuraal_the_ascended
struct boss_zuraal_the_ascended : public BossAI
{
    boss_zuraal_the_ascended(Creature* creature) : BossAI(creature, DATA_ZURAAL_THE_ASCENDED) { }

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
                BL_CAST_TANK(244579);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(244588);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(244653);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 122316 - boss_saprish
struct boss_saprish : public BossAI
{
    boss_saprish(Creature* creature) : BossAI(creature, DATA_SAPRISH) { }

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
                BL_CAST_TANK(246026);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(246943);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(247145);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 122056 - boss_viceroy_nezhar
struct boss_viceroy_nezhar : public BossAI
{
    boss_viceroy_nezhar(Creature* creature) : BossAI(creature, DATA_VICEROY_NEZHAR) { }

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
                BL_CAST_TANK(244750);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(244751);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(246324);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 124729 - boss_lura
struct boss_lura : public BossAI
{
    boss_lura(Creature* creature) : BossAI(creature, DATA_LURA) { }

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
                BL_CAST_TANK(245289);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(245393);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(247795);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};


class instance_seat_of_the_triumvirate : public InstanceMapScript
{
public:
    instance_seat_of_the_triumvirate() : InstanceMapScript("instance_seat_of_the_triumvirate", 1753) { }

    struct instance_seat_of_the_triumvirate_InstanceMapScript : public InstanceScript
    {
        instance_seat_of_the_triumvirate_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("SOT");
            SetBossNumber(SOTEncounterCount);
            LoadObjectData(SOTCreatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_seat_of_the_triumvirate_InstanceMapScript(map);
    }
};

void AddSC_instance_seat_of_the_triumvirate()
{
    new instance_seat_of_the_triumvirate();
    RegisterCreatureAI(boss_zuraal_the_ascended);
    RegisterCreatureAI(boss_saprish);
    RegisterCreatureAI(boss_viceroy_nezhar);
    RegisterCreatureAI(boss_lura);
}
