// quest_awaken_dracthyr — каркас C++-скрипта TrinityCore (12.x)
// Кампания 159 «Пробуждение драктиров»; ScriptName: quest_awaken_dracthyr
// Привязки: квест 64864 Пробудитесь, драктиры
// TODO: реализовать механику квеста.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "Player.h"
#include "QuestDef.h"

class quest_awaken_dracthyr : public QuestScript
{
public:
    quest_awaken_dracthyr() : QuestScript("quest_awaken_dracthyr") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus != QUEST_STATUS_REWARDED)
            return;
        // TODO
    }
};

void AddSC_quest_awaken_dracthyr()
{
    new quest_awaken_dracthyr();
}
