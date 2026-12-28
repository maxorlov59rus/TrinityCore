/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "DFRemainingCommon.h"

// The Nokhud Offensive

enum NOKData : uint32
{
    DATA_GRANYTH = 0,
    DATA_RAGING_TEMPEST = 1,
    DATA_TEERA = 2,
    DATA_MARUUK = 2,
    DATA_BALAKAR_KHAN = 3,
};

enum NOKCreatures : uint32
{
    BOSS_GRANYTH = 186616,
    BOSS_RAGING_TEMPEST = 186615,
    BOSS_TEERA = 186339,
    BOSS_MARUUK = 186338,
    BOSS_BALAKAR_KHAN = 186151,
};

enum NOKSpells : uint32
{
    SPELL_TECTONIC_STOMP = 385916,
    SPELL_EARTHSHATTER = 443499,
    SPELL_STORMSURGE = 386694,
    SPELL_CONDUCTIVE_MARK = 371624,
    SPELL_FRIGHTFUL_ROAR = 386063,
    SPELL_IRON_SPEAR = 376634,
    SPELL_STORMSHIELD = 386223,
};

static uint32 const NOKEncounterCount = 5;

ObjectData const nokhud_offensive_creatureData[] =
{
    { BOSS_GRANYTH, DATA_GRANYTH },
    { BOSS_RAGING_TEMPEST, DATA_RAGING_TEMPEST },
    { BOSS_TEERA, DATA_TEERA },
    { BOSS_MARUUK, DATA_MARUUK },
    { BOSS_BALAKAR_KHAN, DATA_BALAKAR_KHAN },
    { 0, 0 }
};

// 186616 - Granyth
struct boss_granyth : public BossAI
{
    boss_granyth(Creature* creature) : BossAI(creature, DATA_GRANYTH) { }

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
                DF_CAST_TANK(SPELL_TECTONIC_STOMP);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_EARTHSHATTER);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 186615 - The Raging Tempest
struct boss_raging_tempest : public BossAI
{
    boss_raging_tempest(Creature* creature) : BossAI(creature, DATA_RAGING_TEMPEST) { }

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
                DF_CAST_TANK(SPELL_STORMSURGE);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_CONDUCTIVE_MARK);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 186339 - Teera
struct boss_teera : public BossAI
{
    boss_teera(Creature* creature) : BossAI(creature, DATA_TEERA) { }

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

// 186338 - Maruuk
struct boss_maruuk : public BossAI
{
    boss_maruuk(Creature* creature) : BossAI(creature, DATA_MARUUK) { }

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
                DF_CAST_SELF(SPELL_EARTHSHATTER);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 186151 - Balakar Khan
struct boss_balakar_khan : public BossAI
{
    boss_balakar_khan(Creature* creature) : BossAI(creature, DATA_BALAKAR_KHAN) { }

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
                DF_CAST_TANK(SPELL_IRON_SPEAR);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_STORMSHIELD);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            case 3:
                DF_CAST_SELF(SPELL_STORMSURGE);
                events.ScheduleEvent(3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

class instance_nokhud_offensive : public InstanceMapScript
{
public:
    instance_nokhud_offensive() : InstanceMapScript("instance_nokhud_offensive", 2516) { }

    struct instance_nokhud_offensive_InstanceMapScript : public InstanceScript
    {
        instance_nokhud_offensive_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("NOK");
            SetBossNumber(NOKEncounterCount);
            LoadObjectData(nokhud_offensive_creatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_nokhud_offensive_InstanceMapScript(map);
    }
};

void AddSC_instance_nokhud_offensive()
{
    new instance_nokhud_offensive();
    RegisterCreatureAI(boss_granyth);
    RegisterCreatureAI(boss_raging_tempest);
    RegisterCreatureAI(boss_teera);
    RegisterCreatureAI(boss_maruuk);
    RegisterCreatureAI(boss_balakar_khan);
}
