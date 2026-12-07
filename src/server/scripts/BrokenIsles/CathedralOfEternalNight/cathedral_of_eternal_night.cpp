/* This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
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

#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "InstanceScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "GameObject.h"
#include "cathedral_of_eternal_night.h"

enum NalashaSpells
{
    SPELL_SPIDER_CALL = 239052,
    SPELL_VANISH      = 237395,
    SPELL_VENOM_STORM = 239266
};

struct npc_nalasha : public ScriptedAI
{
    npc_nalasha(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(SPELL_SPIDER_CALL, 5s);
        events.ScheduleEvent(SPELL_VANISH, 5s);
        events.ScheduleEvent(SPELL_VENOM_STORM, 5s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (GameObject* door = me->GetMap()->GetGameObject(_instance ? _instance->GetGuidData(GO_BOSS1_DOOR_4) : ObjectGuid::Empty))
            door->DestroyForNearbyPlayers();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            DoCast(eventId);
            events.Repeat(5s, 10s);
        }

        me->DoMeleeAttackIfReady();
    }

private:
    EventMap events;
    InstanceScript* _instance;
};

void AddSC_cathedral_of_eternal_night()
{
    RegisterCreatureAI(npc_nalasha);
}
