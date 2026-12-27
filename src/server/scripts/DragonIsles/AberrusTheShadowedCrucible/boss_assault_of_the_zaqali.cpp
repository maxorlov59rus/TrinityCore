/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "aberrus_the_shadowed_crucible.h"

enum boss_assault_of_the_zaqali_Spells : uint32
{
    SPELL_FLAME_REND = 254654,
    SPELL_MOLTEN_BARRIER = 372074,
    SPELL_INFERNO = 19695,
};

enum boss_assault_of_the_zaqali_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 199659 - Warlord Kagni
struct boss_assault_of_the_zaqali : public BossAI
{
    boss_assault_of_the_zaqali(Creature* creature) : BossAI(creature, DATA_ASSAULT_OF_THE_ZAQALI) { }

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
                DoCastSelf(SPELL_FLAME_REND);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_MOLTEN_BARRIER);
                events.ScheduleEvent(EVENT_2, 12s, 18s);
                break;
            case EVENT_3:
                DoCastSelf(SPELL_INFERNO);
                events.ScheduleEvent(EVENT_3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_assault_of_the_zaqali()
{
    RegisterAberrusTheShadowedCrucibleCreatureAI(boss_assault_of_the_zaqali);
}
