/* This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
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

#include "ScriptMgr.h"
#include "Player.h"
#include "DB2Stores.h"

enum JewelcraftingScenes
{
    ACHIEVEMENT_JEWELCRAFTING_GAME = 10587
};

class scene_jewelcrafting_game : public SceneScript
{
public:
    scene_jewelcrafting_game() : SceneScript("scene_jewelcrafting_game") { }

    void OnSceneTriggerEvent(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/, std::string const& triggerName) override
    {
        if (player && triggerName == "achievement")
            if (AchievementEntry const* achievementEntry = sAchievementStore.LookupEntry(ACHIEVEMENT_JEWELCRAFTING_GAME))
                player->CompletedAchievement(achievementEntry);
    }
};

void AddSC_legion_profession_jewelcrafting()
{
    new scene_jewelcrafting_game();
}
