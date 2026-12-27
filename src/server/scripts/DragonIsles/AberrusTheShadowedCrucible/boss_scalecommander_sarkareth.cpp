/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "aberrus_the_shadowed_crucible.h"

enum boss_scalecommander_sarkareth_Spells : uint32
{
    SPELL_SEARING_BREATH = 313973,
    SPELL_ABYSSAL_BREATH = 404456,
    SPELL_SCOURING_ETERNITY = 403513,
};

enum boss_scalecommander_sarkareth_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 205319 - Scalecommander Sarkareth
struct boss_scalecommander_sarkareth : public BossAI
{
    boss_scalecommander_sarkareth(Creature* creature) : BossAI(creature, DATA_SCALECOMMANDER_SARKARETH) { }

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
                DoCastSelf(SPELL_SEARING_BREATH);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_ABYSSAL_BREATH);
                events.ScheduleEvent(EVENT_2, 12s, 18s);
                break;
            case EVENT_3:
                DoCastSelf(SPELL_SCOURING_ETERNITY);
                events.ScheduleEvent(EVENT_3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_scalecommander_sarkareth()
{
    RegisterAberrusTheShadowedCrucibleCreatureAI(boss_scalecommander_sarkareth);
}
