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
#include "ScriptMgr.h"
#include "Player.h"
#include "Creature.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "ScriptedGossip.h"
#include "Map.h"
#include "Log.h"
#include "delve_mode.h"
#include <array>
#include <map>
#include <mutex>
#include <set>

static constexpr uint32 GO_BARRICADE = 326149;
static constexpr uint8 BARRICADES_REQUIRED = 8;
static constexpr std::array<uint32, 3> SomEntries = { 245936, 245937, 245952 };
static constexpr uint32 KILL_TARGET = 30;
static constexpr bool GLADIUS_POS_SET = true;
static constexpr uint32 GLADIUS_ENTRY = 246621;
static constexpr float GLADIUS_X = 11007.2f, GLADIUS_Y = -4253.22f, GLADIUS_Z = 123.792f, GLADIUS_O = 0.0f;
static constexpr uint32 HTL_CONTROLLER = 990600;
static constexpr uint32 GO_VOID_PYLON = 629064;
static constexpr size_t MARCH_PYLONS_REQUIRED = 3;

namespace
{
    struct HtlState
    {
        std::set<ObjectGuid> restoredBarricades;
        std::set<ObjectGuid> pylonsDone;
        uint32 kills = 0;
    };

    std::map<uint32, HtlState> g_states;
    std::mutex g_mutex;

    HtlState* GetState(Map* map)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        return &g_states[map->GetInstanceId()];
    }

    bool BarricadesDone(HtlState* st) { return st->restoredBarricades.size() >= BARRICADES_REQUIRED; }
    bool KillsDone(HtlState* st) { return st->kills >= KILL_TARGET; }
    bool HoldTheLineDone(HtlState* st) { return BarricadesDone(st) && KillsDone(st); }
    bool MarchDone(HtlState* st) { return st->pylonsDone.size() >= MARCH_PYLONS_REQUIRED; }

    void TrySpawnGladius(Player* /*player*/, Map* map, HtlState* st)
    {
        std::lock_guard<std::mutex> lock(g_mutex);

        uint8 variant = DelveMode_GetVariant(map);
        if (variant == DELVE_VARIANT_HOLD_LINE)
        {
            if (!HoldTheLineDone(st))
                return;
        }
        else if (variant == DELVE_VARIANT_MARCH || variant == DELVE_VARIANT_BRIGADE)
        {
            if (!MarchDone(st))
                return;
        }
        else
            return;

        if (!DelveMode_CanSpawnBoss(map))
            return;

        if (!GLADIUS_POS_SET)
        {
            DelveMode_RollbackBossSpawn(map);
            TC_LOG_WARN("scripts.hold_the_line", "HTL: условия выполнены, но GLADIUS_POS не задан — спавн пропущен (map {})", map->GetId());
            return;
        }

        Position const pos(GLADIUS_X, GLADIUS_Y, GLADIUS_Z, GLADIUS_O);
        if (!map->SummonCreature(GLADIUS_ENTRY, pos))
        {
            TC_LOG_WARN("scripts.hold_the_line", "HTL: SummonCreature({}) вернул null (map {})", GLADIUS_ENTRY, map->GetId());
            return;
        }

    }

    void ResetInstance(uint32 instanceId)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_states.erase(instanceId);
    }
}

namespace March
{
    inline void OnPylonActivated(GameObject* go, Player* /*player*/)
    {
        if (!go)
            return;

        Map* map = go->GetMap();
        uint8 const variant = DelveMode_GetVariant(map);
        if (variant != DELVE_VARIANT_MARCH && variant != DELVE_VARIANT_BRIGADE)
            return;
        HtlState* st = GetState(map);
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            if (!st->pylonsDone.insert(go->GetGUID()).second)
                return;
        }

        TrySpawnGladius(nullptr, map, st);
    }
}

class htl_barricade_ai : public GameObjectAI
{
    GameObject* _go;
public:
    explicit htl_barricade_ai(GameObject* go) : GameObjectAI(go), _go(go) { }

    bool OnGossipHello(Player* /*player*/) override
    {
        if (GO_BARRICADE == 0 || DelveMode_GetVariant(_go->GetMap()) != DELVE_VARIANT_HOLD_LINE)
            return false;

        HtlState* st = GetState(_go->GetMap());
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            if (!st->restoredBarricades.insert(_go->GetGUID()).second)
                return false;
        }

        TrySpawnGladius(nullptr, _go->GetMap(), st);
        return true;
    }
};

class htl_pylon_ai : public GameObjectAI
{
    GameObject* _go;
public:
    explicit htl_pylon_ai(GameObject* go) : GameObjectAI(go), _go(go) { }

    bool OnGossipHello(Player* player) override
    {
        March::OnPylonActivated(_go, player);
        return true;
    }
};

class htl_barricade : public GameObjectScript
{
public:
    htl_barricade() : GameObjectScript("htl_barricade") { }
    GameObjectAI* GetAI(GameObject* go) const override { return new htl_barricade_ai(go); }
};

class htl_void_pylon : public GameObjectScript
{
public:
    htl_void_pylon() : GameObjectScript("htl_void_pylon") { }
    GameObjectAI* GetAI(GameObject* go) const override { return new htl_pylon_ai(go); }
};

class go_parhelion_arcane_device : public GameObjectScript
{
public:
    go_parhelion_arcane_device() : GameObjectScript("go_parhelion_arcane_device") { }

    struct go_parhelion_arcane_deviceAI : public GameObjectAI
    {
        explicit go_parhelion_arcane_deviceAI(GameObject* go) : GameObjectAI(go) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            AddGossipItemFor(player, GossipOptionNpc::None, "Использовать импровизированное чародейское устройство", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            SendGossipMenuFor(player, me->GetEntry(), me->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            if (!player)
                return false;

            uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
            ClearGossipMenuFor(player);
            if (action == GOSSIP_ACTION_INFO_DEF + 1 && DelveMode_GetVariant(me->GetMap()) == 4)
                player->CastSpell(player, 1245134, true); // Bombing Run device ability (Wowhead zone comment)
            CloseGossipMenuFor(player);
            return true;
        }
    };

    GameObjectAI* GetAI(GameObject* go) const override { return new go_parhelion_arcane_deviceAI(go); }
};

class htl_kill_tracker : public PlayerScript
{
public:
    htl_kill_tracker() : PlayerScript("htl_kill_tracker") { }

    void OnCreatureKill(Player* killer, Creature* killed) override
    {
        if (!killer || !killed || SomEntries.empty())
            return;

        if (DelveMode_GetVariant(killer->GetMap()) != DELVE_VARIANT_HOLD_LINE)
            return;

        bool isSom = false;
        for (uint32 entry : SomEntries)
            if (killed->GetEntry() == entry)
            {
                isSom = true;
                break;
            }
        if (!isSom)
            return;

        Map* map = killer->GetMap();
        HtlState* st = GetState(map);
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            ++st->kills;
        }
        TrySpawnGladius(killer, map, st);
    }
};

void HTL_Reset(Map* map)
{
    if (map)
        ResetInstance(map->GetInstanceId());
}

void March_Reset(Map* map)
{
    if (map)
        ResetInstance(map->GetInstanceId());
}

void AddSC_hold_the_line()
{
    new htl_barricade();
    new htl_void_pylon();
    new go_parhelion_arcane_device();
    new htl_kill_tracker();
}
