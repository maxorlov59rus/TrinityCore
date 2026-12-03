/*
 * Project Aurora for Trinity Core — 2026. Авторские права защищены.
 * Custom/solo_dungeon.cpp — соло-регистрация в подземелья и рейды.
 *
 * Штатный Dungeon Finder требует полный состав группы, поэтому соло-игрок
 * в очереди не дожидается «попа». Модуль берёт подходящие по уровню
 * подземелья через LFG, регистрирует отряд (одного игрока или существующую
 * группу) и сразу отправляет внутрь.
 *
 * Случайных подземелий на низких уровнях нет, поэтому если набор random пуст,
 * перебираются конкретные подземелья и рейды, подходящие по уровню.
 *
 * Конфиг (worldserver.conf):
 *   SoloDungeon.Enable = 0|1
 *
 * Команда: .solodungeon
 */

#include "ScriptMgr.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Config.h"
#include "DB2Stores.h"
#include "LFGMgr.h"
#include "LFG.h"
#include "Player.h"
#include "RBAC.h"
#include "WorldSession.h"

using namespace Trinity::ChatCommands;

namespace
{
    bool IsEligible(lfg::LFGDungeonData const& dungeon, uint8 level, uint8 expansion)
    {
        if (dungeon.expansion > expansion)
            return false;

        if (dungeon.type != lfg::LFG_TYPE_DUNGEON && dungeon.type != lfg::LFG_TYPE_HEROIC && dungeon.type != lfg::LFG_TYPE_RAID)
            return false;

        if (Optional<ContentTuningLevels> levels = sDB2Manager.GetContentTuningData(dungeon.contentTuningId, {}))
            if (levels->MinLevel > level || level > levels->MaxLevel)
                return false;

        return true;
    }

    class solo_dungeon_commandscript : public CommandScript
    {
    public:
        solo_dungeon_commandscript() : CommandScript("solo_dungeon_commandscript") { }

        std::span<ChatCommandBuilder const> GetCommands() const override
        {
            static ChatCommandTable commandTable =
            {
                { "solodungeon", HandleSoloDungeonCommand, rbac::RBAC_PERM_COMMAND_HELP, Console::No },
            };
            return commandTable;
        }

        // Собирает подходящие по уровню подземелья (случайные/сезонные + резерв по ID)
        static std::vector<std::pair<uint32, lfg::LFGDungeonData const*>> CollectDungeons(Player* player)
        {
            uint8 const level = uint8(player->GetLevel());
            uint8 const expansion = uint8(player->GetSession()->GetExpansion());

            std::set<uint32> entries;
            lfg::LfgDungeonSet set = sLFGMgr->GetRandomAndSeasonalDungeons(level, expansion, {});
            for (uint32 entry : set)
                entries.insert(entry & 0xFFFFFF);

            if (entries.empty())
            {
                for (uint32 id = 1; id <= 3000; ++id)
                    if (lfg::LFGDungeonData const* dungeon = sLFGMgr->GetDungeonData(id))
                        if (IsEligible(*dungeon, level, expansion))
                            entries.insert(dungeon->id);
            }

            std::vector<std::pair<uint32, lfg::LFGDungeonData const*>> out;
            out.reserve(entries.size());
            for (uint32 entry : entries)
                if (lfg::LFGDungeonData const* dungeon = sLFGMgr->GetDungeonData(entry))
                    if (dungeon->map)
                        out.emplace_back(entry, dungeon);
            return out;
        }

        static bool HandleSoloDungeonCommand(ChatHandler* handler, Optional<uint32> pickIndex)
        {
            Player* player = handler->GetSession()->GetPlayer();
            if (!player)
                return false;

            if (!sConfigMgr->GetBoolDefault("SoloDungeon.Enable", false))
            {
                handler->SendSysMessage("SoloDungeon: выключено в конфиге.");
                return true;
            }

            auto dungeons = CollectDungeons(player);
            if (dungeons.empty())
            {
                handler->SendSysMessage("SoloDungeon: нет подходящих по уровню подземелий.");
                return true;
            }

            if (!pickIndex)
            {
                handler->SendSysMessage("SoloDungeon: выберите подземелье (по номеру):");
                uint32 n = 0;
                for (auto const& [entry, dungeon] : dungeons)
                {
                    ++n;
                    handler->PSendSysMessage("  {}) {} (id {}, map {})",
                        n,
                        dungeon->name.c_str(),
                        dungeon->id,
                        dungeon->map);
                }
                handler->SendSysMessage("SoloDungeon: повторно введите .solodungeon <номер>, чтобы войти.");
                return true;
            }

            if (*pickIndex == 0 || *pickIndex > dungeons.size())
            {
                handler->PSendSysMessage("SoloDungeon: нет подземелья с номером {}. Введите .solodungeon для списка.", *pickIndex);
                return true;
            }

            lfg::LFGDungeonData const* target = dungeons[*pickIndex - 1].second;
            if (!target)
                return true;

            // Локальный вход: открываем инстанс на сложности выбранного подземелья
            // (нормал/героик/…), минуя LFG-очередь и ожидание состава группы.
            // CreateMap берёт сложность данжа из m_dungeonDifficulty игрока (см. Player::GetDifficultyID),
            // а не из LfgDungeonsId, поэтому до телепорта выставляем сложность явно,
            // иначе вход шёл бы на сохранённую игроком, а не на выбранную.
            player->SetDungeonDifficultyID(Difficulty(target->difficulty));
            if (!player->TeleportTo({ .Location = WorldLocation(target->map, target->x, target->y, target->z, target->o),
                                      .LfgDungeonsId = target->id }))
                handler->SendSysMessage("SoloDungeon: не удалось телепортироваться в подземелье.");

            TC_LOG_INFO("scripts", "SoloDungeon: {} -> dungeon {} map {} diff {} ({:.1f}, {:.1f}, {:.1f})",
                        player->GetGUID().ToString(), target->id, target->map,
                        uint8(target->difficulty), target->x, target->y, target->z);
            return true;
        }

        static char const* lok_safe(std::string const& s) { return s.c_str(); }
    };
}

void AddSC_SoloDungeon()
{
    new solo_dungeon_commandscript();
}
