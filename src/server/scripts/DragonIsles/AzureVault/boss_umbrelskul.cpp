/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "azure_vault.h"

enum boss_umbrelskul_Spells : uint32
{
    SPELL_CRYSTALLIZE = 341760,
    SPELL_ARCANE_ERUPTION = 238606,
    SPELL_SHATTERING_SHARD = 264550,
};

enum boss_umbrelskul_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 186738 - Umbrelskul
struct boss_umbrelskul : public BossAI
{
    boss_umbrelskul(Creature* creature) : BossAI(creature, DATA_UMBRELSKUL) { }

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
                DoCastSelf(SPELL_CRYSTALLIZE);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_ARCANE_ERUPTION);
                events.ScheduleEvent(EVENT_2, 12s, 18s);
                break;
            case EVENT_3:
                DoCastSelf(SPELL_SHATTERING_SHARD);
                events.ScheduleEvent(EVENT_3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_umbrelskul()
{
    RegisterAzureVaultCreatureAI(boss_umbrelskul);
}
