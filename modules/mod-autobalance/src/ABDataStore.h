/*
 * This file is part of the Avrora Core Project.
 *
 * AutoBalance state storage adapter for TrinityCore 12.x.
 *
 * The original AzerothCore module stores per-object state via
 * Object::CustomData / Map::CustomData (DataMap::Base). TrinityCore 12.x has
 * no such facility, so Avrora Core uses an external, module-owned registry
 * (porting decision: variant 1 - external registry, no core changes).
 *
 * Thread-safety: shared_mutex per registry; returned references are stable
 * for the lifetime of the registry entry (std::unordered_map node-based).
 */

#ifndef AB_DATA_STORE_H
#define AB_DATA_STORE_H

#include "ABCreatureInfo.h"
#include "ABMapInfo.h"
#include "ObjectGuid.h"

#include <shared_mutex>
#include <unordered_map>

class ABDataStore
{
public:
    static ABDataStore& Instance();

    static constexpr char const* CreatureInfoTag = "AutoBalanceCreatureInfo";
    static constexpr char const* MapInfoTag      = "AutoBalanceMapInfo";

    AutoBalanceCreatureInfo& GetCreatureInfo(ObjectGuid const& guid);
    void EraseCreatureInfo(ObjectGuid const& guid);

    AutoBalanceMapInfo& GetMapInfo(uint32 mapId);
    void EraseMapInfo(uint32 mapId);

    void ClearCreatures();
    void ClearMaps();

private:
    ABDataStore() = default;

    std::shared_mutex _creatureMutex;
    std::unordered_map<ObjectGuid, AutoBalanceCreatureInfo> _creatures;

    std::shared_mutex _mapMutex;
    std::unordered_map<uint32, AutoBalanceMapInfo> _maps;
};

#endif
