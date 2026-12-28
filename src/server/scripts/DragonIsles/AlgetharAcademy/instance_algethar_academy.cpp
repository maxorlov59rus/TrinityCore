/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "DFRemainingCommon.h"

// Algeth'ar Academy

enum ALGData : uint32
{
    DATA_VEXAMUS = 0,
    DATA_OVERGROWN_ANCIENT = 1,
    DATA_CRAWTH = 2,
    DATA_ECHO_OF_DORAGOSA = 3,
};

enum ALGCreatures : uint32
{
    BOSS_VEXAMUS = 194181,
    BOSS_OVERGROWN_ANCIENT = 196482,
    BOSS_CRAWTH = 191736,
    BOSS_ECHO_OF_DORAGOSA = 190609,
};

enum ALGSpells : uint32
{
    SPELL_ARCANE_FISSURE = 388545,
    SPELL_MANA_BOMB = 386181,
    SPELL_TECTONIC_STOMP = 385916,
    SPELL_DEAFENING_SCREECH = 191735,
    SPELL_FLAMERIFT = 390715,
};

static uint32 const ALGEncounterCount = 4;

ObjectData const algethar_academy_creatureData[] =
{
    { BOSS_VEXAMUS, DATA_VEXAMUS },
    { BOSS_OVERGROWN_ANCIENT, DATA_OVERGROWN_ANCIENT },
    { BOSS_CRAWTH, DATA_CRAWTH },
    { BOSS_ECHO_OF_DORAGOSA, DATA_ECHO_OF_DORAGOSA },
    { 0, 0 }
};

// 194181 - Vexamus
struct boss_vexamus : public BossAI
{
    boss_vexamus(Creature* creature) : BossAI(creature, DATA_VEXAMUS) { }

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
                DF_CAST_TANK(SPELL_ARCANE_FISSURE);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_MANA_BOMB);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 196482 - Overgrown Ancient
struct boss_overgrown_ancient : public BossAI
{
    boss_overgrown_ancient(Creature* creature) : BossAI(creature, DATA_OVERGROWN_ANCIENT) { }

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
                DF_CAST_TANK(SPELL_ARCANE_FISSURE);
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

// 191736 - Crawth
struct boss_crawth : public BossAI
{
    boss_crawth(Creature* creature) : BossAI(creature, DATA_CRAWTH) { }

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
                DF_CAST_TANK(SPELL_DEAFENING_SCREECH);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_FLAMERIFT);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 190609 - Echo of Doragosa
struct boss_echo_of_doragosa : public BossAI
{
    boss_echo_of_doragosa(Creature* creature) : BossAI(creature, DATA_ECHO_OF_DORAGOSA) { }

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
                DF_CAST_TANK(SPELL_ARCANE_FISSURE);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_MANA_BOMB);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

class instance_algethar_academy : public InstanceMapScript
{
public:
    instance_algethar_academy() : InstanceMapScript("instance_algethar_academy", 2526) { }

    struct instance_algethar_academy_InstanceMapScript : public InstanceScript
    {
        instance_algethar_academy_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("ALG");
            SetBossNumber(ALGEncounterCount);
            LoadObjectData(algethar_academy_creatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_algethar_academy_InstanceMapScript(map);
    }
};

void AddSC_instance_algethar_academy()
{
    new instance_algethar_academy();
    RegisterCreatureAI(boss_vexamus);
    RegisterCreatureAI(boss_overgrown_ancient);
    RegisterCreatureAI(boss_crawth);
    RegisterCreatureAI(boss_echo_of_doragosa);
}
