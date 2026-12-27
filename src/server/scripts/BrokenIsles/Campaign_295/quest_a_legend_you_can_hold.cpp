// quest_a_legend_you_can_hold — каркас C++-скрипта TrinityCore (12.x)
// Кампания 295 «Оплот жрецов»; ScriptName: quest_a_legend_you_can_hold
// Привязки: квест 40706 Настоящая легенда
// TODO: реализовать механику квеста.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "Player.h"
#include "QuestDef.h"

class quest_a_legend_you_can_hold : public QuestScript
{
public:
    quest_a_legend_you_can_hold() : QuestScript("quest_a_legend_you_can_hold") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus != QUEST_STATUS_REWARDED)
            return;
        // TODO
    }
};

void AddSC_quest_a_legend_you_can_hold()
{
    new quest_a_legend_you_can_hold();
}
