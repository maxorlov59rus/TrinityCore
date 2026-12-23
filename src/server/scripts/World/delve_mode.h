#ifndef DELVE_MODE_H
#define DELVE_MODE_H

#include "Common.h"

class Map;

enum DelveVariant : uint8
{
    DELVE_VARIANT_NONE = 0,
    DELVE_VARIANT_HOLD_LINE = 1,
    DELVE_VARIANT_MARCH = 2,
    DELVE_VARIANT_BRIGADE = 3
};

namespace DelveMode
{
    uint8 GetVariant(Map* map);
    void SetVariant(Map* map, uint8 variant);
    bool CanSpawnBoss(Map* map);
    void MarkBossSpawned(Map* map);
}

void HTL_Reset(Map* map);
void March_Reset(Map* map);

#endif
