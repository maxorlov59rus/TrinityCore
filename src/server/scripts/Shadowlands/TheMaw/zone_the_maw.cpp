/*
 * Copyright 2021 FuzionCore Project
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

/* Script Data Start
SDName: 
SDAuthor: Frozen
SD%Complete: %
SDComment: still working on structure.
Script Data End */

#include "ScriptMgr.h"
#include "GameObject.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "GameObjectAI.h"

enum TheMaw
{
	QUEST_A_FRACTURED_BLADE = 59752,
    QUEST_RUINERS_END = 59753,
    QUEST_FEAR_TO_TREAD = 59914,
    QUEST_ON_BLACKENED_WINGS = 59754,
    QUEST_SPEAKING_TO_THE_DEAD = 59758,
    SPELL_DOMINATING = 345180,
    QUEST_THE_LIONS_CAGE = 59759,
    QUEST_FIELD_SEANCE = 59757,
    QUEST_THE_AFFLICTORS_KEY = 59760,
    QUEST_AN_UNDESERVED_FATE = 59761,
};

//326260
struct spell_dominating : public SpellScript
{
    PrepareSpellScript(spell_dominating);

    void HandleAfterCast()
    {
        if (!GetCaster())
            return;

        if (Player* player = GetCaster()->ToPlayer())
            if (player->GetQuestStatus(QUEST_FIELD_SEANCE) == QUEST_STATUS_INCOMPLETE)
                if (Unit* GetTarget = player->GetSelectedUnit())                    
                    if (Creature* creTarget = GetTarget->ToCreature())
                        if (creTarget->GetEntry() == 165909)
                        {
                            creTarget->DespawnOrUnsummon(100ms, 15s);
                            player->KilledMonsterCredit(168009);
                        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dominating::HandleAfterCast);
    }
};

//345180
struct spell_dominating_2 : public SpellScript
{
    PrepareSpellScript(spell_dominating_2);

    void HandleAfterCast()
    {
        if (!GetCaster())
            return;

        if (Player* player = GetCaster()->ToPlayer())
            if (player->GetQuestStatus(QUEST_SPEAKING_TO_THE_DEAD) == QUEST_STATUS_INCOMPLETE)
                if (Unit* GetTarget = player->GetSelectedUnit())                    
                    if (Creature* creTarget = GetTarget->ToCreature())
                        if (creTarget->GetEntry() == 165976 && creTarget->HealthBelowPct(20))
                            player->KilledMonsterCredit(168009);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dominating_2::HandleAfterCast);
    }
};

void AddSC_zone_the_maw()
{
    RegisterSpellScript(spell_dominating);
}
