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

bool DelveMode_SetVariant(Map* map, uint8 variant);
uint8 DelveMode_GetVariant(Map* map);
bool DelveMode_CanSpawnBoss(Map* map);
void DelveMode_RollbackBossSpawn(Map* map);
void DelveMode_Reset(Map* map);

void HTL_Reset(Map* map);
void March_Reset(Map* map);

#endif
