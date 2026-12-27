/*
 * Project Aurora for Trinity Core — 2026. Авторские права защищены.
 * AlliedRaces/vulpera_chain.cpp — квестовая цепочка союзной расы вульпер
 * (quest_template_addon.ScriptName = 'quest_vulpera_chain').
 *
 * Для квестов цепочки (58122 «For the Horde», 58124 «Stranger in a Strange
 * Land» и др.) при взятии засчитываются цели и квест переводится в
 * состояние COMPLETE, чтобы цепочка корректно проходилась при отсутствии
 * части NPC/скриптовых событий.
 */

#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"

namespace AlliedRaces
{
    namespace
    {
        void CreditQuestObjectives(Player* player, Quest const* quest)
        {
            if (!player || !quest)
                return;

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
                    case QUEST_OBJECTIVE_TALKTO:
                        if (objective.ObjectID > 0)
                            player->TalkedToCreature(uint32(objective.ObjectID), ObjectGuid::Empty);
                        break;
                    default:
                        break;
                }
            }
        }
    }

    class quest_vulpera_chain : public QuestScript
    {
    public:
        quest_vulpera_chain() : QuestScript("quest_vulpera_chain") { }

        void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
        {
            if (!player || !quest || newStatus != QUEST_STATUS_INCOMPLETE)
                return;

            CreditQuestObjectives(player, quest);

            if (player->GetQuestStatus(quest->GetQuestId()) == QUEST_STATUS_INCOMPLETE)
                player->CompleteQuest(quest->GetQuestId());
        }
    };
}

void AddSC_AlliedRacesVulpera()
{
    new AlliedRaces::quest_vulpera_chain();
}
