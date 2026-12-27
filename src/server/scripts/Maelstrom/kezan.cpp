/*
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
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

#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"

namespace Scripts::Maelstrom::Kezan
{
namespace Quests
{
    static constexpr uint32 RollingWithMyHomies = 14071;
}

// 14071 - Rolling with my Homies
// Цели квеста — kill-credit существ 48323 (ключи от хотрода), 34957,
// 34958, 34959 (Ace, Gobber, Izzy). Засчитываем цели при взятии квеста.
class quest_rolling_with_my_homies : public QuestScript
{
public:
    quest_rolling_with_my_homies() : QuestScript("quest_rolling_with_my_homies") { }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (!player || !quest || newStatus != QUEST_STATUS_INCOMPLETE)
            return;

        if (quest->GetQuestId() != Quests::RollingWithMyHomies)
            return;

        for (QuestObjective const& objective : quest->GetObjectives())
        {
            if (objective.Type == QUEST_OBJECTIVE_MONSTER && objective.ObjectID > 0)
                player->KilledMonsterCredit(uint32(objective.ObjectID));
        }
    }
};
}

void AddSC_kezan()
{
    using namespace Scripts::Maelstrom::Kezan;

    new quest_rolling_with_my_homies();
}
