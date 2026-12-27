/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "aberrus_the_shadowed_crucible.h"

enum boss_zskarn_the_vigilant_steward_Spells : uint32
{
    SPELL_TACTICAL_DESTRUCTION = 405438,
    SPELL_SEARING_HEAT = 390416,
    SPELL_SEARING_SLAM = 405819,
};

enum boss_zskarn_the_vigilant_steward_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 202637 - Zskarn
struct boss_zskarn_the_vigilant_steward : public BossAI
{
    boss_zskarn_the_vigilant_steward(Creature* creature) : BossAI(creature, DATA_ZSKARN_THE_VIGILANT_STEWARD) { }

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
                DoCastSelf(SPELL_TACTICAL_DESTRUCTION);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_SEARING_HEAT);
                events.ScheduleEvent(EVENT_2, 12s, 18s);
                break;
            case EVENT_3:
                DoCastSelf(SPELL_SEARING_SLAM);
                events.ScheduleEvent(EVENT_3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_zskarn_the_vigilant_steward()
{
    RegisterAberrusTheShadowedCrucibleCreatureAI(boss_zskarn_the_vigilant_steward);
}
