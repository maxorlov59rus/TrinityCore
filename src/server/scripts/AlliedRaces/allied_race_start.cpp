/*
 * Project Aurora for Trinity Core — 2026. Авторские права защищены.
 * AlliedRaces/allied_race_start.cpp — выбор стартовой локации союзных рас.
 *
 * Официальные стартовые позиции лежат в `playercreateinfo`.
 * «Реализованная» (общая) точка лежит в `world.allied_race_start_override`.
 *
 * Конфиг (worldserver.conf):
 *   AlliedRaces.CustomStartPositions = 0|1
 *   AlliedRaces.CustomStartRaces     = "27,28,35,36,29,30,31,34,37"
 *
 * Важно: в CharacterHandler персонаж сохраняется в базу ДО вызова OnCreate,
 * поэтому одной перезаписи объекта недостаточно — позиция пишется в таблицу
 * `characters` напрямую, иначе при входе персонаж окажется в официальной точке.
 * Домашний приют (hearthstone) выставляется на первом входе.
 *
 * Драктиры (раса 52/70) не затрагиваются.
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "Log.h"

#include <algorithm>
#include <charconv>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace AlliedRaces
{
    namespace
    {
        constexpr char const* CONF_ENABLE = "AlliedRaces.CustomStartPositions";
        constexpr char const* CONF_RACES  = "AlliedRaces.CustomStartRaces";

        std::vector<uint32> ParseIds(std::string_view list)
        {
            std::vector<uint32> ids;
            size_t pos = 0;

            while (pos <= list.size())
            {
                size_t comma = list.find(',', pos);
                std::string_view token = list.substr(pos, comma == std::string_view::npos ? std::string_view::npos : comma - pos);

                while (!token.empty() && (token.front() == ' ' || token.front() == '\t'))
                    token.remove_prefix(1);
                while (!token.empty() && (token.back() == ' ' || token.back() == '\t'))
                    token.remove_suffix(1);

                if (!token.empty())
                {
                    uint32 id = 0;
                    auto [ptr, ec] = std::from_chars(token.data(), token.data() + token.size(), id);
                    if (ec == std::errc() && ptr == token.data() + token.size())
                        ids.push_back(id);
                }

                if (comma == std::string_view::npos)
                    break;

                pos = comma + 1;
            }

            return ids;
        }

        struct StartPosition
        {
            uint32 MapId = 0;
            float X = 0.0f;
            float Y = 0.0f;
            float Z = 0.0f;
            float O = 0.0f;
        };

        std::map<uint32, StartPosition> LoadOverrides()
        {
            std::map<uint32, StartPosition> result;

            QueryResult qr = WorldDatabase.Query("SELECT race, map, position_x, position_y, position_z, orientation FROM allied_race_start_override WHERE enabled = 1");
            if (!qr)
                return result;

            do
            {
                Field* fields = qr->Fetch();

                StartPosition pos;
                pos.MapId = fields[1].GetUInt16();
                pos.X = fields[2].GetFloat();
                pos.Y = fields[3].GetFloat();
                pos.Z = fields[4].GetFloat();
                pos.O = fields[5].GetFloat();

                if (pos.MapId)
                    result[fields[0].GetUInt8()] = pos;
            } while (qr->NextRow());

            return result;
        }
    }

    class allied_race_start : public PlayerScript
    {
        std::vector<uint32> _enabledRaces;
        std::map<uint32, StartPosition> _positions;

        bool IsCustomRace(uint32 race)
        {
            return std::find(_enabledRaces.begin(), _enabledRaces.end(), race) != _enabledRaces.end();
        }

        StartPosition const* GetPosition(uint32 race)
        {
            if (_positions.empty())
                _positions = LoadOverrides();

            auto itr = _positions.find(race);
            return itr == _positions.end() ? nullptr : &itr->second;
        }

    public:
        allied_race_start() : PlayerScript("allied_race_start")
        {
            bool const enabled = sConfigMgr->GetBoolDefault(CONF_ENABLE, false);
            _enabledRaces = ParseIds(sConfigMgr->GetStringDefault(CONF_RACES, ""));

            std::string list;
            for (uint32 race : _enabledRaces)
            {
                if (!list.empty())
                    list += ',';

                list += std::to_string(race);
            }

            TC_LOG_INFO("scripts", "AlliedRaces: custom start positions {}, races: [{}]",
                        enabled ? "enabled" : "disabled", list);
        }

        void OnCreate(Player* player) override
        {
            if (!player)
                return;

            if (!sConfigMgr->GetBoolDefault(CONF_ENABLE, false))
                return;

            uint32 const race = player->GetRace();
            if (!IsCustomRace(race))
                return;

            StartPosition const* pos = GetPosition(race);
            if (!pos)
                return;

            CharacterDatabase.PExecute(
                "UPDATE `characters` SET `map` = {}, `position_x` = {:.6f}, `position_y` = {:.6f}, "
                "`position_z` = {:.6f}, `orientation` = {:.6f} WHERE `guid` = {}",
                pos->MapId, pos->X, pos->Y, pos->Z, pos->O, player->GetGUID().GetCounter());

            TC_LOG_INFO("scripts", "AlliedRaces: race {} created at map {} ({:.1f}, {:.1f}, {:.1f})",
                        race, pos->MapId, pos->X, pos->Y, pos->Z);
        }

        void OnLogin(Player* player, bool firstLogin) override
        {
            if (!player || !firstLogin)
                return;

            if (!sConfigMgr->GetBoolDefault(CONF_ENABLE, false))
                return;

            uint32 const race = player->GetRace();
            if (!IsCustomRace(race))
                return;

            if (!GetPosition(race))
                return;

            player->SetHomebind(player->GetWorldLocation(), player->GetZoneId());
        }
    };
}

void AddSC_AlliedRacesStart()
{
    new AlliedRaces::allied_race_start();
}
