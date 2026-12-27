/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "aberrus_the_shadowed_crucible.h"

enum boss_the_amalgamation_chamber_Spells : uint32
{
    SPELL_SHADOWFLAME_NOVA = 222575,
    SPELL_MOLTEN_ERUPTION = 99582,
    SPELL_BLISTERING_HEAT = 417039,
};

enum boss_the_amalgamation_chamber_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 201934 - Shadowflame Amalgamation
struct boss_the_amalgamation_chamber : public BossAI
{
    boss_the_amalgamation_chamber(Creature* creature) : BossAI(creature, DATA_THE_AMALGAMATION_CHAMBER) { }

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
                DoCastSelf(SPELL_SHADOWFLAME_NOVA);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_MOLTEN_ERUPTION);
                events.ScheduleEvent(EVENT_2, 12s, 18s);
                break;
            case EVENT_3:
                DoCastSelf(SPELL_BLISTERING_HEAT);
                events.ScheduleEvent(EVENT_3, 15s, 22s);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        bool otherAlive = false;
        if (me->GetEntry() != BOSS_ETERNAL_BLAZE && me->FindNearestCreature(BOSS_ETERNAL_BLAZE, 500.0f, true))
            otherAlive = true;
        if (me->GetEntry() != BOSS_ESSENCE_OF_SHADOW && me->FindNearestCreature(BOSS_ESSENCE_OF_SHADOW, 500.0f, true))
            otherAlive = true;
        if (me->GetEntry() != BOSS_SHADOWFLAME_AMALGAMATION && me->FindNearestCreature(BOSS_SHADOWFLAME_AMALGAMATION, 500.0f, true))
            otherAlive = true;

        if (!otherAlive)
            BossAI::JustDied(killer);
    }
};

void AddSC_boss_the_amalgamation_chamber()
{
    RegisterAberrusTheShadowedCrucibleCreatureAI(boss_the_amalgamation_chamber);
}
