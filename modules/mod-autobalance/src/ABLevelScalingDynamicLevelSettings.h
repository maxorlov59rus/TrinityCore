/* Avrora Core port: AC DataMap::Base removed; storage adapter for TC 12.x will be implemented in ABUtils port. */
/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE
 */

#ifndef __AB_LEVEL_SCALING_DYNAMIC_LEVEL_SETTINGS_H
#define __AB_LEVEL_SCALING_DYNAMIC_LEVEL_SETTINGS_H


class AutoBalanceLevelScalingDynamicLevelSettings
{
public:
    AutoBalanceLevelScalingDynamicLevelSettings() {}
    AutoBalanceLevelScalingDynamicLevelSettings(int skipHigher, int skipLower, int ceiling, int floor) :
        skipHigher(skipHigher), skipLower(skipLower), ceiling(ceiling), floor(floor) {}

    int skipHigher = 0;
    int skipLower  = 0;
    int ceiling    = 1;
    int floor      = 1;
};

#endif
