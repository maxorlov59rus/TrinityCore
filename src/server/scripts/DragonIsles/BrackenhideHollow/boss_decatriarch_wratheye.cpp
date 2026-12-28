/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "DragonflightCompat.h"
#include "Zone_BrackenhideHollow.h"
#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"

enum WratheyeSpells
{
    SPELL_WITHERING_ROT            = 373896,
    SPELL_DECAYSTRIKE              = 373917,
    SPELL_ROTBURST_TOTEM_SUMMON    = 373944,
    SPELL_ROTBURST_TOTEM_DAMAGE    = 373939,
    SPELL_DECAYING_STRENGTH        = 374186,
    SPELL_WITHERING_ROT_ERUPTION   = 373909,
    SPELL_WITHERING_ROT_NOVA       = 385194,
    SPELL_DECAY_BREATH             = 376170,
    SPELL_DECAY_BREATH_CLOUD       = 376149,
    SPELL_DISORIENTING_ILLNESS     = 385361
};

enum WratheyeEvents
{
    EVENT_DECAYSTRIKE          = 1,
    EVENT_ROTBURST_TOTEM       = 2,
    EVENT_DECAYING_STRENGTH    = 3,
    EVENT_DECAY_BREATH         = 4,
    EVENT_WITHERING_ROT        = 5
};

enum WratheyeTexts
{
    SAY_AGGRO                  = 0,
    SAY_DECAYING_STRENGTH      = 1,
    SAY_ROTBURST_TOTEM         = 2,
    SAY_SLAY                   = 3,
    SAY_DEATH                  = 4
};

struct boss_decatriarch_wratheye : public BossAI
{
    boss_decatriarch_wratheye(Creature* creature) : BossAI(creature, DATA_DECATRIARCH_WRATHEYE) { }

    void Reset() override
    {
        BossAI::Reset();
        me->SetPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, 100);
        me->SetPower(POWER_ENERGY, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_DECAYSTRIKE, 8s);
        events.ScheduleEvent(EVENT_ROTBURST_TOTEM, 15s);
        events.ScheduleEvent(EVENT_DECAYING_STRENGTH, 20s);
        events.ScheduleEvent(EVENT_DECAY_BREATH, 25s);
        events.ScheduleEvent(EVENT_WITHERING_ROT, 12s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DECAYSTRIKE:
                if (Unit* victim = me->GetVictim())
                    DoCast(victim, SPELL_DECAYSTRIKE);
                events.ScheduleEvent(EVENT_DECAYSTRIKE, 10s, 14s);
                break;
            case EVENT_ROTBURST_TOTEM:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    me->CastSpell(target->GetPosition(), SPELL_ROTBURST_TOTEM_SUMMON, false);
                Talk(SAY_ROTBURST_TOTEM);
                events.ScheduleEvent(EVENT_ROTBURST_TOTEM, 20s, 25s);
                break;
            case EVENT_DECAYING_STRENGTH:
                DoCastSelf(SPELL_DECAYING_STRENGTH);
                Talk(SAY_DECAYING_STRENGTH);
                events.ScheduleEvent(EVENT_DECAYING_STRENGTH, 22s, 28s);
                break;
            case EVENT_DECAY_BREATH:
                DoCastSelf(SPELL_DECAY_BREATH);
                events.ScheduleEvent(EVENT_DECAY_BREATH, 24s, 30s);
                break;
            case EVENT_WITHERING_ROT:
                DoCastAOE(SPELL_WITHERING_ROT_ERUPTION);
                events.ScheduleEvent(EVENT_WITHERING_ROT, 16s, 22s);
                break;
            default:
                break;
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        BossAI::JustDied(killer);
    }
};

void AddSC_boss_decatriarch_wratheye()
{
    RegisterBrackenhideHollowCreatureAI(boss_decatriarch_wratheye);
}
