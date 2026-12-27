#include "delve_mode.h"
#include "Map.h"
#include <unordered_map>

namespace
{
    class DelveMode
    {
    public:
        static DelveMode& instance()
        {
            static DelveMode inst;
            return inst;
        }

        bool SetVariant(uint32 instanceId, uint8 variant)
        {
            if (variant != DELVE_VARIANT_HOLD_LINE && variant != DELVE_VARIANT_MARCH &&
                variant != DELVE_VARIANT_BRIGADE)
                return false;

            State& st = s_state[instanceId];
            st.variant = variant;
            st.bossSpawned = false;
            return true;
        }

        uint8 GetVariant(uint32 instanceId) const
        {
            auto itr = s_state.find(instanceId);
            return itr != s_state.end() ? itr->second.variant : DELVE_VARIANT_NONE;
        }

        bool CanSpawnBoss(uint32 instanceId)
        {
            State& st = s_state[instanceId];
            if (st.variant == DELVE_VARIANT_NONE || st.bossSpawned)
                return false;

            st.bossSpawned = true;
            return true;
        }

        void RollbackBossSpawn(uint32 instanceId)
        {
            auto itr = s_state.find(instanceId);
            if (itr != s_state.end())
                itr->second.bossSpawned = false;
        }

        void Reset(uint32 instanceId) { s_state.erase(instanceId); }

    private:
        struct State
        {
            uint8 variant = DELVE_VARIANT_NONE;
            bool bossSpawned = false;
        };
        std::unordered_map<uint32, State> s_state;
    };
}

bool DelveMode_SetVariant(Map* map, uint8 variant)
{
    return map && DelveMode::instance().SetVariant(map->GetInstanceId(), variant);
}

uint8 DelveMode_GetVariant(Map* map)
{
    return map ? DelveMode::instance().GetVariant(map->GetInstanceId()) : uint8(DELVE_VARIANT_NONE);
}

bool DelveMode_CanSpawnBoss(Map* map)
{
    return map && DelveMode::instance().CanSpawnBoss(map->GetInstanceId());
}

void DelveMode_RollbackBossSpawn(Map* map)
{
    if (map)
        DelveMode::instance().RollbackBossSpawn(map->GetInstanceId());
}

void DelveMode_Reset(Map* map)
{
    if (map)
        DelveMode::instance().Reset(map->GetInstanceId());
}

void AddSC_delve_mode() { }
