/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "DFRemainingCommon.h"

// Neltharus

enum NLTData : uint32
{
    DATA_MAGMATUSK = 0,
    DATA_FORGEMASTER_GOREK = 1,
    DATA_CHARGATH_BANE_OF_SCALES = 2,
    DATA_WARLORD_SARGHA = 3,
};

enum NLTCreatures : uint32
{
    BOSS_MAGMATUSK = 181861,
    BOSS_FORGEMASTER_GOREK = 189478,
    BOSS_CHARGATH_BANE_OF_SCALES = 189340,
    BOSS_WARLORD_SARGHA = 189901,
};

enum NLTSpells : uint32
{
    SPELL_MOLTEN_BITE = 275940,
    SPELL_BURNING_EMBER = 374855,
    SPELL_FORGESTRIKE = 314937,
    SPELL_ANVIL_STRIKE = 401306,
    SPELL_ARCING_SLASH = 280570,
    SPELL_FLAMERIFT = 390715,
    SPELL_THE_DRAGONS_KILN = 377204,
    SPELL_BURNING_GROUND = 377542,
    SPELL_THE_DRAGONS_ERUPTION = 391773,
};

static uint32 const NLTEncounterCount = 4;

ObjectData const neltharus_creatureData[] =
{
    { BOSS_MAGMATUSK, DATA_MAGMATUSK },
    { BOSS_FORGEMASTER_GOREK, DATA_FORGEMASTER_GOREK },
    { BOSS_CHARGATH_BANE_OF_SCALES, DATA_CHARGATH_BANE_OF_SCALES },
    { BOSS_WARLORD_SARGHA, DATA_WARLORD_SARGHA },
    { 0, 0 }
};

// 181861 - Magmatusk
struct boss_magmatusk : public BossAI
{
    boss_magmatusk(Creature* creature) : BossAI(creature, DATA_MAGMATUSK) { }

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
                DF_CAST_TANK(SPELL_MOLTEN_BITE);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_BURNING_EMBER);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 189478 - Forgemaster Gorek
struct boss_forgemaster_gorek : public BossAI
{
    boss_forgemaster_gorek(Creature* creature) : BossAI(creature, DATA_FORGEMASTER_GOREK) { }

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
                DF_CAST_TANK(SPELL_FORGESTRIKE);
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

// 189340 - Chargath, Bane of Scales
struct boss_chargath_bane_of_scales : public BossAI
{
    boss_chargath_bane_of_scales(Creature* creature) : BossAI(creature, DATA_CHARGATH_BANE_OF_SCALES) { }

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
                DF_CAST_TANK(SPELL_ARCING_SLASH);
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

// 189901 - Warlord Sargha
struct boss_warlord_sargha : public BossAI
{
    boss_warlord_sargha(Creature* creature) : BossAI(creature, DATA_WARLORD_SARGHA) { }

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
                DF_CAST_TANK(SPELL_THE_DRAGONS_KILN);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_BURNING_GROUND);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            case 3:
                DF_CAST_SELF(SPELL_THE_DRAGONS_ERUPTION);
                events.ScheduleEvent(3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

class instance_neltharus : public InstanceMapScript
{
public:
    instance_neltharus() : InstanceMapScript("instance_neltharus", 2519) { }

    struct instance_neltharus_InstanceMapScript : public InstanceScript
    {
        instance_neltharus_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("NLT");
            SetBossNumber(NLTEncounterCount);
            LoadObjectData(neltharus_creatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_neltharus_InstanceMapScript(map);
    }
};

void AddSC_instance_neltharus()
{
    new instance_neltharus();
    RegisterCreatureAI(boss_magmatusk);
    RegisterCreatureAI(boss_forgemaster_gorek);
    RegisterCreatureAI(boss_chargath_bane_of_scales);
    RegisterCreatureAI(boss_warlord_sargha);
}
