/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "aberrus_the_shadowed_crucible.h"

enum boss_echo_of_neltharion_Spells : uint32
{
    SPELL_EBON_DESTRUCTION = 407917,
    SPELL_SHADOWFLAME_BARRAGE = 78621,
    SPELL_UNSTABLE_ESSENCE = 405042,
};

enum boss_echo_of_neltharion_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 204223 - Echo of Neltharion
struct boss_echo_of_neltharion : public BossAI
{
    boss_echo_of_neltharion(Creature* creature) : BossAI(creature, DATA_ECHO_OF_NELTHARION) { }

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
                DoCastSelf(SPELL_EBON_DESTRUCTION);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_SHADOWFLAME_BARRAGE);
                events.ScheduleEvent(EVENT_2, 12s, 18s);
                break;
            case EVENT_3:
                DoCastSelf(SPELL_UNSTABLE_ESSENCE);
                events.ScheduleEvent(EVENT_3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_echo_of_neltharion()
{
    RegisterAberrusTheShadowedCrucibleCreatureAI(boss_echo_of_neltharion);
}
