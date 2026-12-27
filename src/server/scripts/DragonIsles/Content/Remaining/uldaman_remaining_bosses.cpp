/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "DFRemainingCommon.h"
#include "uldaman_legacy_of_tyr.h"

enum UldamanRemainingSpells : uint32
{
    SPELL_BROMACH_STONE_FIST = 338858,
    SPELL_BROMACH_EARTHSHATTER = 261677,
    SPELL_EMBERON_FAN_THE_FLAMES = 383845,
    SPELL_EMBERON_BLAZING_SPEAR = 401119,
    SPELL_DEIOS_TEMPORAL_VORTEX = 245089,
    SPELL_DEIOS_TEMPORAL_BREATH = 416139
};

// 184018 - Bromach
struct boss_bromach : public BossAI
{
    boss_bromach(Creature* creature) : BossAI(creature, DATA_BROMACH) { }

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
                DF_CAST_TANK(SPELL_BROMACH_STONE_FIST);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_BROMACH_EARTHSHATTER);
                events.ScheduleEvent(2, 15s, 21s);
                break;
            default:
                break;
        }
    }
};

// 184422 - Emberon
struct boss_emberon : public BossAI
{
    boss_emberon(Creature* creature) : BossAI(creature, DATA_EMBERON) { }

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
                DF_CAST_TANK(SPELL_EMBERON_FAN_THE_FLAMES);
                events.ScheduleEvent(1, 10s, 15s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_EMBERON_BLAZING_SPEAR);
                events.ScheduleEvent(2, 16s, 22s);
                break;
            default:
                break;
        }
    }
};

// 184125 - Chrono-Lord Deios
struct boss_chrono_lord_deios : public BossAI
{
    boss_chrono_lord_deios(Creature* creature) : BossAI(creature, DATA_CHRONO_LORD_DEIOS) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 7s);
        events.ScheduleEvent(2, 15s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                DF_CAST_TANK(SPELL_DEIOS_TEMPORAL_VORTEX);
                events.ScheduleEvent(1, 10s, 15s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_DEIOS_TEMPORAL_BREATH);
                events.ScheduleEvent(2, 17s, 24s);
                break;
            default:
                break;
        }
    }
};

void AddSC_uldaman_remaining_bosses()
{
    RegisterUldamanLegacyOfTyrCreatureAI(boss_bromach);
    RegisterUldamanLegacyOfTyrCreatureAI(boss_emberon);
    RegisterUldamanLegacyOfTyrCreatureAI(boss_chrono_lord_deios);
}
