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
#include "ScriptedCreature.h"
#include "ObjectAccessor.h"
#include "Player.h"

/*
 * Legion Invasion Points (map 1779)
 */

enum InvasionPoint
{
    MAP_INVASION_POINT          = 1779,
    MAP_ARGUS                   = 1669,

    AREA_BOZI                   = 9025,
    AREA_AURINOR                = 9100,
    AREA_NAIGTAL                = 9102,
    AREA_REKINDLING             = 9126,
    AREA_CEN_GAR                = 9126,
    AREA_VAL                    = 9127,
    AREA_SANGUA                 = 9128,
    AREA_BONICH                 = 9180,

    AREA_MATRON_FOLNUNA         = 9295,
    AREA_PIT_LORD_VILEMUS       = 9296,
    AREA_INQUISITOR_METO        = 9297,
    AREA_OCCULARUS              = 9298,
    AREA_SOTANATHOR             = 9299,
    AREA_MISTRESS_ALLURADEL     = 9300,

    ENTRY_AURINOR               = 125849,
    ENTRY_SANGUA                = 125863,
    ENTRY_CEN_GAR               = 126120,
    ENTRY_VAL                   = 126499,
    ENTRY_BONICH                = 126547,
    ENTRY_NAIGTAL               = 126593,

    ENTRY_MATRON_FOLNUNA        = 127528,
    ENTRY_PIT_LORD_VILEMUS      = 127531,
    ENTRY_SOTANATHOR            = 127532,
    ENTRY_OCCULARUS             = 127533,
    ENTRY_INQUISITOR_METO       = 127535,
    ENTRY_MISTRESS_ALLURADEL    = 127536,

    SPELL_CAMERA_SHAKE          = 247165,
    SPELL_ENTER_RIFT            = 247069
};

struct InvasionPointTransport : public ScriptedAI
{
    InvasionPointTransport(Creature* creature) : ScriptedAI(creature) { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        ScriptedAI::UpdateAI(diff);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!who || !who->IsInWorld())
            return;
        if (!who->ToPlayer() || who->ToPlayer()->IsBeingTeleported())
            return;

        if (me->IsWithinDistInMap(who, 5.0f))
        {
            if (!who->HasAura(SPELL_CAMERA_SHAKE))
                who->CastSpell(who, SPELL_CAMERA_SHAKE, true);
        }
        else if (me->GetDistance(who->GetPosition()) > 20.0f)
        {
            if (who->HasAura(SPELL_CAMERA_SHAKE))
                who->CastSpell(who, SPELL_ENTER_RIFT, true);
        }
    }

    void OnSpellClick(Unit* clicker, bool /*spellClickHandled*/) override
    {
        if (!clicker || !clicker->IsInWorld())
            return;

        Player* player = clicker->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (!player || player->IsBeingTeleported() || player->IsInCombat())
            return;

        if (player->GetMapId() == MAP_INVASION_POINT)
        {
            switch (player->GetZoneId())
            {
                case AREA_AURINOR:
                    ScheduleTeleport(player, MAP_ARGUS, -3360.526855f, 9072.964844f, -169.297348f, 4.630715f);
                    break;
                case AREA_SANGUA:
                    ScheduleTeleport(player, MAP_ARGUS, 1821.763306f, 1054.987793f, 500.846313f, 1.178095f);
                    break;
                case AREA_CEN_GAR:
                    ScheduleTeleport(player, MAP_ARGUS, -2763.675049f, 9221.212891f, -169.888443f, 4.802709f);
                    break;
                case AREA_VAL:
                    ScheduleTeleport(player, MAP_ARGUS, 746.55481f, 2030.94812f, 389.840881f, 0.808971f);
                    break;
                case AREA_BONICH:
                    ScheduleTeleport(player, MAP_ARGUS, -2229.262207f, 9372.748047f, -61.536499f, 4.432786f);
                    break;
                case AREA_NAIGTAL:
                    ScheduleTeleport(player, MAP_ARGUS, 5778.810059f, 9256.361328f, -29.84708f, 2.364054f);
                    break;
                case AREA_MATRON_FOLNUNA:
                    ScheduleTeleport(player, MAP_ARGUS, 2023.66272f, 1511.363403f, 408.588531f, 5.249556f);
                    break;
                case AREA_SOTANATHOR:
                    ScheduleTeleport(player, MAP_ARGUS, 5525.2207f, 10081.260742f, -87.965446f, 0.938551f);
                    break;
                case AREA_OCCULARUS:
                    ScheduleTeleport(player, MAP_ARGUS, -2922.463135f, 9385.199219f, -161.835892f, 2.387616f);
                    break;
                case AREA_INQUISITOR_METO:
                    ScheduleTeleport(player, MAP_ARGUS, -3227.92749f, 9117.825195f, -164.370453f, 1.925f);
                    break;
                case AREA_PIT_LORD_VILEMUS:
                    ScheduleTeleport(player, MAP_ARGUS, -2467.131104f, 9158.651367f, -158.561127f, 5.173422f);
                    break;
                case AREA_MISTRESS_ALLURADEL:
                    ScheduleTeleport(player, MAP_ARGUS, -2684.626465f, 8992.457031f, -137.700745f, 0.814413f);
                    break;
                default:
                    break;
            }
        }
        else if (player->GetMapId() == MAP_ARGUS)
        {
            switch (me->GetEntry())
            {
                case ENTRY_AURINOR:
                    ScheduleTeleport(player, MAP_INVASION_POINT, -4021.612305f, -4988.64502f, 128.886917f, 0.749271f);
                    break;
                case ENTRY_SANGUA:
                    ScheduleTeleport(player, MAP_INVASION_POINT, -1399.284668f, 898.30896f, 90.495483f, 2.988442f);
                    break;
                case ENTRY_CEN_GAR:
                    ScheduleTeleport(player, MAP_INVASION_POINT, 755.068237f, 721.636108f, 42.011993f, 3.318307f);
                    break;
                case ENTRY_VAL:
                    ScheduleTeleport(player, MAP_INVASION_POINT, -4162.79834f, 653.500305f, 18.220989f, 5.713767f);
                    break;
                case ENTRY_BONICH:
                    ScheduleTeleport(player, MAP_INVASION_POINT, -3794.919434f, -8168.500977f, 9.968992f, 1.346958f);
                    break;
                case ENTRY_NAIGTAL:
                    ScheduleTeleport(player, MAP_INVASION_POINT, -1759.375854f, -1418.573608f, 28.905785f, 4.119423f);
                    break;
                case ENTRY_MATRON_FOLNUNA:
                    ScheduleTeleport(player, MAP_INVASION_POINT, 4488.693359f, 6589.942871f, 42.011726f, 3.347366f);
                    break;
                case ENTRY_SOTANATHOR:
                    ScheduleTeleport(player, MAP_INVASION_POINT, -1394.851685f, 8359.411133f, 92.464943f, 2.615384f);
                    break;
                case ENTRY_OCCULARUS:
                    ScheduleTeleport(player, MAP_INVASION_POINT, -10030.005859f, 2789.192383f, 18.917389f, 5.776608f);
                    break;
                case ENTRY_INQUISITOR_METO:
                    ScheduleTeleport(player, MAP_INVASION_POINT, 5705.858398f, -1421.4198f, 28.22085f, 4.186173f);
                    break;
                case ENTRY_PIT_LORD_VILEMUS:
                    ScheduleTeleport(player, MAP_INVASION_POINT, -1447.170044f, 8329.870117f, 83.507f, 2.58556f);
                    break;
                case ENTRY_MISTRESS_ALLURADEL:
                    ScheduleTeleport(player, MAP_INVASION_POINT, 5266.467285f, -9763.751953f, 9.773649f, 0.997414f);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void ScheduleTeleport(Player* player, uint16 map, float x, float y, float z, float orientation)
    {
        ObjectGuid playerGuid = player->GetGUID();
        _scheduler.Schedule(1s, [playerGuid, map, x, y, z, orientation](TaskContext /*context*/)
        {
            Player* teleportee = ObjectAccessor::FindConnectedPlayer(playerGuid);
            if (!teleportee || !teleportee->IsInWorld() || teleportee->IsBeingTeleported())
                return;

            teleportee->TeleportTo(map, x, y, z, orientation);
        });
    }

    TaskScheduler _scheduler;
};

void AddSC_zone_invasion_point()
{
    RegisterCreatureAI(InvasionPointTransport);
}
