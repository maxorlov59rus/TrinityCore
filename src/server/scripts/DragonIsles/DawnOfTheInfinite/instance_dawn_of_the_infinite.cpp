/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "DFRemainingCommon.h"

// Dawn of the Infinite

enum DWNData : uint32
{
    DATA_CHRONIKAR = 0,
    DATA_MANIFESTED_TIMEWAYS = 1,
    DATA_BLIGHT_OF_GALAKROND = 2,
    DATA_TYR_THE_INFINITE_KEEPER = 3,
    DATA_MORCHIE = 4,
    DATA_TIME_LOST_BATTLEFIELD = 5,
    DATA_IRIDIKRON = 6,
    DATA_MUROZOND = 7,
};

enum DWNCreatures : uint32
{
    BOSS_CHRONIKAR = 198995,
    BOSS_MANIFESTED_TIMEWAYS = 198996,
    BOSS_BLIGHT_OF_GALAKROND = 198997,
    BOSS_TYR_THE_INFINITE_KEEPER = 198998,
    BOSS_MORCHIE = 198999,
    BOSS_TIME_LOST_BATTLEFIELD = 199001,
    BOSS_IRIDIKRON = 204459,
    BOSS_MUROZOND = 54432,
};

enum DWNSpells : uint32
{
    SPELL_FLAMERIFT = 390715,
    SPELL_TEMPORAL_BREATH = 416139,
    SPELL_TEMPORAL_VORTEX = 245089,
    SPELL_STORMSURGE = 386694,
    SPELL_BLIGHT_BREATH = 61125,
    SPELL_NECROTIC_PLAGUE = 70337,
    SPELL_TYRS_JUDGEMENT = 374223,
    SPELL_ANVIL_STRIKE = 401306,
    SPELL_TIME_BOMB = 51121,
    SPELL_ARCANE_FISSURE = 388537,
    SPELL_FRIGHTFUL_ROAR = 386063,
    SPELL_TECTONIC_STOMP = 385916,
    SPELL_EARTHSHATTER = 443499,
    SPELL_LAVA_BREATH = 280423,
};

static uint32 const DWNEncounterCount = 8;

ObjectData const dawn_of_the_infinite_creatureData[] =
{
    { BOSS_CHRONIKAR, DATA_CHRONIKAR },
    { BOSS_MANIFESTED_TIMEWAYS, DATA_MANIFESTED_TIMEWAYS },
    { BOSS_BLIGHT_OF_GALAKROND, DATA_BLIGHT_OF_GALAKROND },
    { BOSS_TYR_THE_INFINITE_KEEPER, DATA_TYR_THE_INFINITE_KEEPER },
    { BOSS_MORCHIE, DATA_MORCHIE },
    { BOSS_TIME_LOST_BATTLEFIELD, DATA_TIME_LOST_BATTLEFIELD },
    { BOSS_IRIDIKRON, DATA_IRIDIKRON },
    { BOSS_MUROZOND, DATA_MUROZOND },
    { 0, 0 }
};

// 198995 - Chronikar
struct boss_chronikar : public BossAI
{
    boss_chronikar(Creature* creature) : BossAI(creature, DATA_CHRONIKAR) { }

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
                DF_CAST_TANK(SPELL_FLAMERIFT);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_TEMPORAL_BREATH);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 198996 - Manifested Timeways
struct boss_manifested_timeways : public BossAI
{
    boss_manifested_timeways(Creature* creature) : BossAI(creature, DATA_MANIFESTED_TIMEWAYS) { }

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
                DF_CAST_TANK(SPELL_TEMPORAL_VORTEX);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_STORMSURGE);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 198997 - Blight of Galakrond
struct boss_blight_of_galakrond : public BossAI
{
    boss_blight_of_galakrond(Creature* creature) : BossAI(creature, DATA_BLIGHT_OF_GALAKROND) { }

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
                DF_CAST_TANK(SPELL_BLIGHT_BREATH);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_NECROTIC_PLAGUE);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 198998 - Tyr, the Infinite Keeper
struct boss_tyr_the_infinite_keeper : public BossAI
{
    boss_tyr_the_infinite_keeper(Creature* creature) : BossAI(creature, DATA_TYR_THE_INFINITE_KEEPER) { }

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
                DF_CAST_TANK(SPELL_TYRS_JUDGEMENT);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_ANVIL_STRIKE);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 198999 - Morchie
struct boss_morchie : public BossAI
{
    boss_morchie(Creature* creature) : BossAI(creature, DATA_MORCHIE) { }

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
                DF_CAST_TANK(SPELL_TIME_BOMB);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_ARCANE_FISSURE);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 199001 - Time-Lost Battlefield
struct boss_time_lost_battlefield : public BossAI
{
    boss_time_lost_battlefield(Creature* creature) : BossAI(creature, DATA_TIME_LOST_BATTLEFIELD) { }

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
                DF_CAST_TANK(SPELL_FRIGHTFUL_ROAR);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_TECTONIC_STOMP);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 204459 - Iridikron
struct boss_iridikron : public BossAI
{
    boss_iridikron(Creature* creature) : BossAI(creature, DATA_IRIDIKRON) { }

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
                DF_CAST_TANK(SPELL_EARTHSHATTER);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_LAVA_BREATH);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 54432 - Murozond
struct boss_murozond : public BossAI
{
    boss_murozond(Creature* creature) : BossAI(creature, DATA_MUROZOND) { }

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
                DF_CAST_TANK(SPELL_TEMPORAL_VORTEX);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_TEMPORAL_BREATH);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

class instance_dawn_of_the_infinite : public InstanceMapScript
{
public:
    instance_dawn_of_the_infinite() : InstanceMapScript("instance_dawn_of_the_infinite", 2579) { }

    struct instance_dawn_of_the_infinite_InstanceMapScript : public InstanceScript
    {
        instance_dawn_of_the_infinite_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("DWN");
            SetBossNumber(DWNEncounterCount);
            LoadObjectData(dawn_of_the_infinite_creatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_dawn_of_the_infinite_InstanceMapScript(map);
    }
};

void AddSC_instance_dawn_of_the_infinite()
{
    new instance_dawn_of_the_infinite();
    RegisterCreatureAI(boss_chronikar);
    RegisterCreatureAI(boss_manifested_timeways);
    RegisterCreatureAI(boss_blight_of_galakrond);
    RegisterCreatureAI(boss_tyr_the_infinite_keeper);
    RegisterCreatureAI(boss_morchie);
    RegisterCreatureAI(boss_time_lost_battlefield);
    RegisterCreatureAI(boss_iridikron);
    RegisterCreatureAI(boss_murozond);
}
