// quest_lights_arsenal — каркас C++-скрипта TrinityCore (12.x)
// Кампания 270 «Midnight»; ScriptName: quest_lights_arsenal
// Привязки: квест 86848 Арсенал Света
// TODO: реализовать механику квеста.
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "Player.h"
#include "QuestDef.h"

class quest_lights_arsenal : public QuestScript
{
public:
    quest_lights_arsenal() : QuestScript("quest_lights_arsenal") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus != QUEST_STATUS_REWARDED)
            return;
        // TODO
    }
};

void AddSC_quest_lights_arsenal()
{
    new quest_lights_arsenal();
}
