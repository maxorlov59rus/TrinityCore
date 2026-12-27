/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "aberrus_the_shadowed_crucible.h"

enum boss_magmorax_Spells : uint32
{
    SPELL_MAGMA_BREATH = 393783,
    SPELL_SEARING_HEAT = 391251,
    SPELL_MOLTEN_ERUPTION = 99582,
};

enum boss_magmorax_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 201579 - Magmorax
struct boss_magmorax : public BossAI
{
    boss_magmorax(Creature* creature) : BossAI(creature, DATA_MAGMORAX) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_1, 6s);
        events.ScheduleEvent(EVENT_2, 13s);
        events.ScheduleEvent(EVENT_3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_1:
                DoCastSelf(SPELL_MAGMA_BREATH);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_SEARING_HEAT);
                events.ScheduleEvent(EVENT_2, 12s, 18s);
                break;
            case EVENT_3:
                DoCastSelf(SPELL_MOLTEN_ERUPTION);
                events.ScheduleEvent(EVENT_3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_magmorax()
{
    RegisterAberrusTheShadowedCrucibleCreatureAI(boss_magmorax);
}
