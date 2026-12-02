/*
 * Project Aurora for Trinity Core — 2026. Авторские права защищены.
 * AlliedRaces/nightborne_quests.cpp — автовыполнение квестов,
 * которые нечем закрыть: их цели ссылаются на кредит-существ без спавнов
 * (например, 99482 «Thalyssra bandaged», 98312 «Search Shal'Aran»).
 *
 * Конфиг (worldserver.conf):
 *   AlliedRaces.AutoCompleteQuests   = 0|1
 *   AlliedRaces.AutoCompleteQuestIds = "40123,40009,40010"
 *
 * Срабатывает в момент взятия квеста: статус становится INCOMPLETE,
 * после чего квест сразу переводится в COMPLETE и его можно сдать.
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "ObjectMgr.h"
#include "Config.h"
#include "Log.h"

#include <algorithm>
#include <charconv>
#include <string>
#include <string_view>
#include <vector>

namespace AlliedRaces
{
    namespace
    {
        constexpr char const* CONF_ENABLE = "AlliedRaces.AutoCompleteQuests";
        constexpr char const* CONF_IDS    = "AlliedRaces.AutoCompleteQuestIds";
        constexpr char const* CONF_REWARD = "AlliedRaces.AutoRewardQuests";

        std::vector<uint32> ParseQuestIds(std::string_view list)
        {
            std::vector<uint32> ids;
            size_t pos = 0;

            while (pos <= list.size())
            {
                size_t comma = list.find(',', pos);
                std::string_view token = list.substr(pos, comma == std::string_view::npos ? std::string_view::npos : comma - pos);

                while (!token.empty() && (token.front() == ' ' || token.front() == '\t'))
                    token.remove_prefix(1);
                while (!token.empty() && (token.back() == ' ' || token.back() == '\t'))
                    token.remove_suffix(1);

                if (!token.empty())
                {
                    uint32 id = 0;
                    auto [ptr, ec] = std::from_chars(token.data(), token.data() + token.size(), id);
                    if (ec == std::errc() && ptr == token.data() + token.size())
                        ids.push_back(id);
                }

                if (comma == std::string_view::npos)
                    break;

                pos = comma + 1;
            }

            return ids;
        }
    }

    class nightborne_autocomplete_quests : public PlayerScript
    {
    public:
        nightborne_autocomplete_quests() : PlayerScript("nightborne_autocomplete_quests")
        {
            bool const enabled = sConfigMgr->GetBoolDefault(CONF_ENABLE, false);
            std::vector<uint32> const ids = ParseQuestIds(sConfigMgr->GetStringDefault(CONF_IDS, ""));

            std::string list;
            for (uint32 id : ids)
            {
                if (!list.empty())
                    list += ',';

                list += std::to_string(id);
            }

            TC_LOG_INFO("scripts", "AlliedRaces: auto-complete {}, auto-reward {}, quests: [{}]",
                        enabled ? "enabled" : "disabled",
                        sConfigMgr->GetBoolDefault(CONF_REWARD, false) ? "enabled" : "disabled", list);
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

        void AutoComplete(Player* player, uint32 questId)
        {
            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (!quest)
            {
                TC_LOG_ERROR("scripts", "AlliedRaces: quest {} not found", questId);
                return;
            }

            CreditObjectives(player, quest);
            player->CompleteQuest(questId);

            TC_LOG_INFO("scripts", "AlliedRaces: quest {} auto-completed for {}",
                        questId, player->GetGUID().ToString());

            if (!sConfigMgr->GetBoolDefault(CONF_REWARD, false))
                return;

            if (player->CanRewardQuest(quest, LootItemType::Item, 0, false))
            {
                player->RewardQuest(quest, LootItemType::Item, 0, player, false);

                TC_LOG_INFO("scripts", "AlliedRaces: quest {} reward granted to {}",
                            questId, player->GetGUID().ToString());
            }
        }

        void OnQuestStatusChange(Player* player, uint32 questId) override
        {
            if (!player || !questId)
                return;

            if (player->GetQuestStatus(questId) != QUEST_STATUS_INCOMPLETE)
                return;

            if (!sConfigMgr->GetBoolDefault(CONF_ENABLE, false))
                return;

            std::vector<uint32> const ids = ParseQuestIds(sConfigMgr->GetStringDefault(CONF_IDS, ""));
            if (std::ranges::find(ids, questId) == ids.end())
                return;

            AutoComplete(player, questId);
        }

        void OnLogin(Player* player, bool /*firstLogin*/) override
        {
            if (!player)
                return;

            if (!sConfigMgr->GetBoolDefault(CONF_ENABLE, false))
                return;

            for (uint32 questId : ParseQuestIds(sConfigMgr->GetStringDefault(CONF_IDS, "")))
            {
                QuestStatus const status = player->GetQuestStatus(questId);
                if (status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE)
                    AutoComplete(player, questId);
            }
        }
    };
}

void AddSC_AlliedRacesQuests()
{
    new AlliedRaces::nightborne_autocomplete_quests();
}
