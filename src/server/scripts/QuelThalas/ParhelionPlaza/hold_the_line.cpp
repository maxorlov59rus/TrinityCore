#include "ScriptMgr.h"
#include "Player.h"
#include "Creature.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Map.h"
#include "Log.h"
#include "delve_mode.h"
#include <array>
#include <map>
#include <mutex>
#include <set>

static constexpr uint32 GO_BARRICADE = 0;
static constexpr uint8 BARRICADES_REQUIRED = 8;
static constexpr std::array<uint32, 3> SomEntries = { 245936, 245937, 245952 };
static constexpr uint32 KILL_TARGET = 30;
static constexpr bool GLADIUS_POS_SET = false;
static constexpr uint32 GLADIUS_ENTRY = 246621;
static constexpr float GLADIUS_X = 0.0f, GLADIUS_Y = 0.0f, GLADIUS_Z = 0.0f, GLADIUS_O = 0.0f;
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
        else if (variant == DELVE_VARIANT_MARCH)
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
        if (DelveMode_GetVariant(map) != DELVE_VARIANT_MARCH)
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
    new htl_kill_tracker();
}
