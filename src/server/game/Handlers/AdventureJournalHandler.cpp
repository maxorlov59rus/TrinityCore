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

#include "WorldSession.h"
#include "AdventureJournalPackets.h"
#include "DB2Stores.h"
#include "GossipDef.h"
#include "ObjectMgr.h"
#include "Player.h"

namespace
{
// Campaigns of the "Catch-Up Quest Chain" / «Цепочка заданий для догоняющих» mode.
// Their quests are normally started from the Adventure Guide instead of a quest giver.
constexpr uint32 CatchUpCampaignIds[] = { 315 /* Осада нагорья Арати */, 318 /* Кампания для догоняющих: The War Within */ };

bool TryOpenCatchUpQuestFromAdventureJournal(Player* player, int32 adventureJournalId)
{
    uint32 id = adventureJournalId >= 0 ? uint32(adventureJournalId) : uint32(-adventureJournalId);
    if (!id)
        return false;

    // Some client builds pass the campaign id directly when the player clicks the catch-up campaign.
    bool isCatchUpCampaign = false;
    for (uint32 campaignId : CatchUpCampaignIds)
        if (campaignId == id)
            isCatchUpCampaign = true;

    if (isCatchUpCampaign)
    {
        for (CampaignXQuestLineEntry const* campaignQuestLine : sCampaignXQuestLineStore)
        {
            if (campaignQuestLine->CampaignID != id)
                continue;

            QuestLineXQuestEntry const* firstQuestLineQuest = nullptr;
            for (QuestLineXQuestEntry const* questLineQuest : sQuestLineXQuestStore)
            {
                if (questLineQuest->QuestLineID != campaignQuestLine->QuestLineID)
                    continue;

                if (!firstQuestLineQuest || questLineQuest->OrderIndex < firstQuestLineQuest->OrderIndex)
                    firstQuestLineQuest = questLineQuest;
            }

            if (!firstQuestLineQuest)
                continue;

            if (Quest const* quest = sObjectMgr->GetQuestTemplate(firstQuestLineQuest->QuestID))
            {
                if (player->CanTakeQuest(quest, true))
                {
                    player->PlayerTalkClass->SendQuestGiverQuestDetails(quest, player->GetGUID(), true, false);
                    return true;
                }
            }
        }
    }

    // Fallback for clients that pass the first quest id of the Arathi catch-up chain (90882-90911).
    if (id >= 90882 && id <= 90911)
    {
        if (Quest const* quest = sObjectMgr->GetQuestTemplate(id))
        {
            if (player->CanTakeQuest(quest, true))
            {
                player->PlayerTalkClass->SendQuestGiverQuestDetails(quest, player->GetGUID(), true, false);
                return true;
            }
        }
    }

    return false;
}
}

void WorldSession::HandleAdventureJournalOpenQuest(WorldPackets::AdventureJournal::AdventureJournalOpenQuest& openQuest)
{
    if (ChrClassUIDisplayEntry const* uiDisplay = sDB2Manager.GetUiDisplayForClass(Classes(_player->GetClass())))
        if (!_player->MeetPlayerCondition(uiDisplay->AdvGuidePlayerConditionID))
            return;

    AdventureJournalEntry const* adventureJournal = sAdventureJournalStore.LookupEntry(openQuest.AdventureJournalID);
    if (!adventureJournal)
    {
        TryOpenCatchUpQuestFromAdventureJournal(_player, openQuest.AdventureJournalID);
        return;
    }

    if (!_player->MeetPlayerCondition(adventureJournal->PlayerConditionID))
        return;

    Quest const* quest = sObjectMgr->GetQuestTemplate(adventureJournal->QuestID);
    if (!quest)
        return;

    if (_player->CanTakeQuest(quest, true))
        _player->PlayerTalkClass->SendQuestGiverQuestDetails(quest, _player->GetGUID(), true, false);
}

void WorldSession::HandleAdventureJournalUpdateSuggestions(WorldPackets::AdventureJournal::AdventureJournalUpdateSuggestions& updateSuggestions)
{
    if (ChrClassUIDisplayEntry const* uiDisplay = sDB2Manager.GetUiDisplayForClass(Classes(_player->GetClass())))
        if (!_player->MeetPlayerCondition(uiDisplay->AdvGuidePlayerConditionID))
            return;

    WorldPackets::AdventureJournal::AdventureJournalDataResponse response;
    response.OnLevelUp = updateSuggestions.OnLevelUp;

    for (AdventureJournalEntry const* adventureJournal : sAdventureJournalStore)
    {
        if (_player->MeetPlayerCondition(adventureJournal->PlayerConditionID))
        {
            WorldPackets::AdventureJournal::AdventureJournalEntry adventureJournalData;
            adventureJournalData.AdventureJournalID = int32(adventureJournal->ID);
            adventureJournalData.Priority = int32(adventureJournal->PriorityMax);
            response.Entries.push_back(adventureJournalData);
        }
    }

    SendPacket(response.Write());
}

void WorldSession::HandleEncounterJournalStartArathiRPE(WorldPackets::AdventureJournal::EncounterJournalStartArathiRPE& /*packet*/)
{
    if (!_player)
        return;

    // Кнопка «Начало» в разделе «Обучение» Путеводителя: запуск режима догоняющих
    // «Осада нагорья Арати» и телепорт в стартовую точку квеста 90882.
    _player->TeleportTo(2927, -1085.0f, -3554.0f, 50.0f, 0.0f);
}
