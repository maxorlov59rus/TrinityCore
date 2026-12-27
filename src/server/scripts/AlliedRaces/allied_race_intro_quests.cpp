/*
 * Project Aurora for Trinity Core — 2026. Авторские права защищены.
 * AlliedRaces/allied_race_intro_quests.cpp — автозавершение родных стартовых
 * цепочек союзных рас и новых рас (хараниры, земельники) при первом входе.
 *
 * Список цепочек лежит в таблице world.allied_race_intro_quests (race, quest).
 * Награды выдаются из quest_template — как на официальном сервере.
 *
 * Конфиг (worldserver.conf):
 *   AlliedRaces.IntroQuests      = 0|1  — включить автозавершение цепочек
 *   AlliedRaces.AutoRewardQuests = 0|1  — выдавать награду сразу
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "ObjectMgr.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "Log.h"

#include <map>
#include <vector>

namespace AlliedRaces
{
    namespace
    {
        constexpr char const* CONF_ENABLE = "AlliedRaces.IntroQuests";
        constexpr char const* CONF_REWARD = "AlliedRaces.AutoRewardQuests";

        std::map<uint32, std::vector<uint32>> LoadIntroQuests()
        {
            std::map<uint32, std::vector<uint32>> result;

            QueryResult qr = WorldDatabase.Query("SELECT race, quest FROM allied_race_intro_quests ORDER BY race, quest");
            if (!qr)
                return result;

            do
            {
                Field* fields = qr->Fetch();
                result[fields[0].GetUInt8()].push_back(fields[1].GetUInt32());
            } while (qr->NextRow());

            return result;
        }

        void CreditObjectives(Player* player, Quest const* quest)
        {
            for (QuestObjective const& objective : quest->GetObjectives())
            {
                switch (objective.Type)
                {
                    case QUEST_OBJECTIVE_MONSTER:
                        if (objective.ObjectID > 0)
                            player->KilledMonsterCredit(uint32(objective.ObjectID));
                        break;

                    case QUEST_OBJECTIVE_ITEM:
                        if (objective.ObjectID > 0 && objective.Amount > 0)
                            player->ItemAddedQuestCheck(uint32(objective.ObjectID), uint32(objective.Amount));
                        break;

                    default:
                        break;
                }
            }
        }

        void CompleteAndReward(Player* player, uint32 questId)
        {
            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (!quest)
                return;

            QuestStatus status = player->GetQuestStatus(questId);

            if (status == QUEST_STATUS_NONE)
            {
                player->AddQuest(quest, nullptr);
                status = player->GetQuestStatus(questId);
            }

            if (status != QUEST_STATUS_INCOMPLETE && status != QUEST_STATUS_COMPLETE)
                return;

            if (status == QUEST_STATUS_INCOMPLETE)
            {
                CreditObjectives(player, quest);
                player->CompleteQuest(questId);
            }

            TC_LOG_INFO("scripts", "AlliedRaces: intro quest {} completed for {}",
                        questId, player->GetGUID().ToString());

            if (!sConfigMgr->GetBoolDefault(CONF_REWARD, false))
                return;

            if (player->CanRewardQuest(quest, LootItemType::Item, 0, false))
            {
                player->RewardQuest(quest, LootItemType::Item, 0, player, false);

                TC_LOG_INFO("scripts", "AlliedRaces: intro quest {} reward granted to {}",
                            questId, player->GetGUID().ToString());
            }
        }
    }

    class allied_race_intro_quests : public PlayerScript
    {
        std::map<uint32, std::vector<uint32>> _quests;

    public:
        allied_race_intro_quests() : PlayerScript("allied_race_intro_quests"), _quests(LoadIntroQuests())
        {
            TC_LOG_INFO("scripts", "AlliedRaces: intro quests {}, races with chains: {}",
                        sConfigMgr->GetBoolDefault(CONF_ENABLE, false) ? "enabled" : "disabled",
                        _quests.size());
        }

        void OnLogin(Player* player, bool firstLogin) override
        {
            if (!player || !firstLogin)
                return;

            if (!sConfigMgr->GetBoolDefault(CONF_ENABLE, false))
                return;

            auto itr = _quests.find(player->GetRace());
            if (itr == _quests.end())
                return;

            for (uint32 questId : itr->second)
                CompleteAndReward(player, questId);
        }
    };
}

void AddSC_AlliedRacesIntroQuests()
{
    new AlliedRaces::allied_race_intro_quests();
}
