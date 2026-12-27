/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "aberrus_the_shadowed_crucible.h"

enum boss_the_forgotten_experiments_Spells : uint32
{
    SPELL_RENDING_BITE = 265536,
    SPELL_SHADOWFLAME_NOVA = 222575,
    SPELL_UNSTABLE_ESSENCE = 405042,
};

enum boss_the_forgotten_experiments_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 200912, 200913, 200918 - Neldris, Thadrion, Rionthus
struct boss_the_forgotten_experiments : public BossAI
{
    boss_the_forgotten_experiments(Creature* creature) : BossAI(creature, DATA_THE_FORGOTTEN_EXPERIMENTS) { }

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
                DoCastSelf(SPELL_RENDING_BITE);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_SHADOWFLAME_NOVA);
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

    void JustDied(Unit* killer) override
    {
        bool otherAlive = false;
        if (me->GetEntry() != BOSS_NELDRIS && me->FindNearestCreature(BOSS_NELDRIS, 500.0f, true))
            otherAlive = true;
        if (me->GetEntry() != BOSS_THADRION && me->FindNearestCreature(BOSS_THADRION, 500.0f, true))
            otherAlive = true;
        if (me->GetEntry() != BOSS_RIONTHUS && me->FindNearestCreature(BOSS_RIONTHUS, 500.0f, true))
            otherAlive = true;
        if (!otherAlive)
            BossAI::JustDied(killer);
    }
};

void AddSC_boss_the_forgotten_experiments()
{
    RegisterAberrusTheShadowedCrucibleCreatureAI(boss_the_forgotten_experiments);
}
