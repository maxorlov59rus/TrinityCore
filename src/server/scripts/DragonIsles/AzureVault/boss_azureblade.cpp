/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "azure_vault.h"

enum boss_azureblade_Spells : uint32
{
    SPELL_ARCANE_CLEAVE = 372222,
    SPELL_MANA_SIPHON = 194617,
    SPELL_CHARGED_STOMP = 324608,
};

enum boss_azureblade_Events : uint32
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3
};

// 186739 - Azureblade
struct boss_azureblade : public BossAI
{
    boss_azureblade(Creature* creature) : BossAI(creature, DATA_AZUREBLADE) { }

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
                DoCastSelf(SPELL_ARCANE_CLEAVE);
                events.ScheduleEvent(EVENT_1, 9s, 14s);
                break;
            case EVENT_2:
                DoCastSelf(SPELL_MANA_SIPHON);
                events.ScheduleEvent(EVENT_2, 12s, 18s);
                break;
            case EVENT_3:
                DoCastSelf(SPELL_CHARGED_STOMP);
                events.ScheduleEvent(EVENT_3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_azureblade()
{
    RegisterAzureVaultCreatureAI(boss_azureblade);
}
