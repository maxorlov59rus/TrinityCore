/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */
#include "DraenorCommon.h"

// instance_iron_docks (map 1195)

enum IRDData : uint32
{
    DATA_FLESHRENDER_NOKGAR = 0,
    DATA_GRIMRAIL_ENFORCERS = 1,
    DATA_OSHIR = 2,
    DATA_SKULLOC = 3,
};

static uint32 const IRDEncounterCount = 4;

static ObjectData const IRDCreatureData[] =
{
    { 81305, DATA_FLESHRENDER_NOKGAR },
    { 80805, DATA_GRIMRAIL_ENFORCERS },
    { 79852, DATA_OSHIR },
    { 83612, DATA_SKULLOC },
    { 0, 0 }
};

// 81305 - boss_fleshrender_nokgar
struct boss_fleshrender_nokgar : public BossAI
{
    boss_fleshrender_nokgar(Creature* creature) : BossAI(creature, DATA_FLESHRENDER_NOKGAR) { }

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
                DR_CAST_TANK(164426);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DR_CAST_SELF(164504);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                DR_CAST_SELF(164632);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 80805 - boss_grimrail_enforcers
struct boss_grimrail_enforcers : public BossAI
{
    boss_grimrail_enforcers(Creature* creature) : BossAI(creature, DATA_GRIMRAIL_ENFORCERS) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                DR_CAST_TANK(163665);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DR_CAST_SELF(181089);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            default:
                break;
        }
    }
};

// 79852 - boss_oshir
struct boss_oshir : public BossAI
{
    boss_oshir(Creature* creature) : BossAI(creature, DATA_OSHIR) { }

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
                DR_CAST_TANK(161256);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DR_CAST_SELF(161309);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                DR_CAST_SELF(162415);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 83612 - boss_skulloc
struct boss_skulloc : public BossAI
{
    boss_skulloc(Creature* creature) : BossAI(creature, DATA_SKULLOC) { }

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
                DR_CAST_TANK(168227);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DR_CAST_SELF(168929);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                DR_CAST_SELF(169129);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};


class instance_iron_docks : public InstanceMapScript
{
public:
    instance_iron_docks() : InstanceMapScript("instance_iron_docks", 1195) { }

    struct instance_iron_docks_InstanceMapScript : public InstanceScript
    {
        instance_iron_docks_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("IRD");
            SetBossNumber(IRDEncounterCount);
            LoadObjectData(IRDCreatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_iron_docks_InstanceMapScript(map);
    }
};

void AddSC_instance_iron_docks()
{
    new instance_iron_docks();
    RegisterCreatureAI(boss_fleshrender_nokgar);
    RegisterCreatureAI(boss_grimrail_enforcers);
    RegisterCreatureAI(boss_oshir);
    RegisterCreatureAI(boss_skulloc);
}
