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

// Адаптация автоматического world quest 42269 «The Soultakers» для ядра без world-quest offering.
// ID квеста и трёх NPC подтверждены Warcraft Wiki и клиентом 12.1.5.70961:
// QuestV2CliTask 42269, QuestObjective 283998/283999/284000, QuestPOIBlob 42928/47332 (map 1220).
// Точка рядом со спавнами 106981/106982/106984 взята из живой БД TDB 1210.26091.
// Никаких новых NPC, координат, текстов или GM-команд не добавляется.

#include "ScriptMgr.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"

#include <cmath>

namespace
{
    constexpr uint32 QUEST_SOULTAKERS = 42269;
    constexpr uint32 SOULTAKERS_MAP = 1220;
    constexpr float SOULTAKERS_X = 4878.42f;
    constexpr float SOULTAKERS_Y = 520.09f;

    // Серверный радиус выдачи, выбранный вокруг подтверждённого кластера спавнов трёх NPC
    // (они стоят в пределах ~20 ярдов друг от друга). Это не Blizzlike-константа из DB2.
    constexpr float SOULTAKERS_RADIUS = 100.0f;

    void TryOfferSoultakersQuest(Player* player)
    {
        if (!player || player->GetMapId() != SOULTAKERS_MAP)
            return;

        if (player->GetQuestStatus(QUEST_SOULTAKERS) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(QUEST_SOULTAKERS))
            return;

        float distance = std::hypot(player->GetPositionX() - SOULTAKERS_X, player->GetPositionY() - SOULTAKERS_Y);
        if (distance > SOULTAKERS_RADIUS)
            return;

        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_SOULTAKERS);
        if (!quest || !player->CanAddQuest(quest, false) || !player->CanTakeQuest(quest, false))
            return;

        player->AddQuestAndCheckCompletion(quest, nullptr);
    }

    class player_quest_42269_soultakers : public PlayerScript
    {
    public:
        player_quest_42269_soultakers() : PlayerScript("player_quest_42269_soultakers") {}

        void OnLogin(Player* player, bool /*firstLogin*/) override
        {
            TryOfferSoultakersQuest(player);
        }

        void OnMapChanged(Player* player) override
        {
            TryOfferSoultakersQuest(player);
        }

        void OnUpdateZone(Player* player, uint32 /*newZone*/, uint32 /*newArea*/) override
        {
            TryOfferSoultakersQuest(player);
        }
    };
}

void AddSC_quest_42269_soultakers()
{
    new player_quest_42269_soultakers();
}
