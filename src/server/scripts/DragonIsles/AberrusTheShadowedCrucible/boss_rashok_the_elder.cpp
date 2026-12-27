/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "aberrus_the_shadowed_crucible.h"

enum boss_rashok_the_elder_Spells : uint32
{
    SPELL_SEARING_SLAM = 405819,
    SPELL_ERUPTING_SLAM = 183707,
    SPELL_CONDUCTIVE_STRIKE = 376827,
};

enum boss_rashok_the_elder_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 201320 - Rashok
struct boss_rashok_the_elder : public BossAI
{
    boss_rashok_the_elder(Creature* creature) : BossAI(creature, DATA_RASHOK_THE_ELDER) { }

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
                DoCastSelf(SPELL_SEARING_SLAM);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_ERUPTING_SLAM);
                events.ScheduleEvent(EVENT_2, 12s, 18s);
                break;
            case EVENT_3:
                DoCastSelf(SPELL_CONDUCTIVE_STRIKE);
                events.ScheduleEvent(EVENT_3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_rashok_the_elder()
{
    RegisterAberrusTheShadowedCrucibleCreatureAI(boss_rashok_the_elder);
}
