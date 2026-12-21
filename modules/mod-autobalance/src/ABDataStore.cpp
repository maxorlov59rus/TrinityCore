/*
 * This file is part of the Avrora Core Project.
 * AutoBalance external state registry (see ABDataStore.h).
 */

#include "ABDataStore.h"

ABDataStore& ABDataStore::Instance()
{
    static ABDataStore instance;
    return instance;
}

AutoBalanceCreatureInfo& ABDataStore::GetCreatureInfo(ObjectGuid const& guid)
{
    std::unique_lock lock(_creatureMutex);
    return _creatures[guid];
}

void ABDataStore::EraseCreatureInfo(ObjectGuid const& guid)
{
    std::unique_lock lock(_creatureMutex);
    _creatures.erase(guid);
}

AutoBalanceMapInfo& ABDataStore::GetMapInfo(uint32 mapId)
{
    std::unique_lock lock(_mapMutex);
    return _maps[mapId];
}

void ABDataStore::EraseMapInfo(uint32 mapId)
{
    std::unique_lock lock(_mapMutex);
    _maps.erase(mapId);
}

void ABDataStore::ClearCreatures()
{
    std::unique_lock lock(_creatureMutex);
    _creatures.clear();
}

void ABDataStore::ClearMaps()
{
    std::unique_lock lock(_mapMutex);
    _maps.clear();
}
