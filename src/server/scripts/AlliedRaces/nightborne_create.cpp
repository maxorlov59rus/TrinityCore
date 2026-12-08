/*
 * Project Aurora for Trinity Core — 2026. Авторские права защищены.
 * AlliedRaces/nightborne_create.cpp — раса 27 (Ночнорождённые).
 *
 * Хук PlayerScript::OnCreate: вызывается ядром после создания персонажа
 * (ScriptMgr.cpp:2112, FOREACH_SCRIPT(PlayerScript)->OnCreate(player)).
 *
 * Назначение: записать в лог факт создания ночнорождённого — без изменения
 * расы/класса (SetRace ядром не поддерживается, смена расы — только
 * пересозданием персонажа).
 *
 * Все данные (квесты кампании, НПС старта, торговля) — в SQL, не здесь.
 *
 * Регистрация: скрипты каталога модуля собираются CollectAndAddSourceFiles
 * только из файлов верхнего уровня (рекурсию включает вызов из CMake для
 * статических модулей), поэтому объявление Add${Module}Scripts() должно
 * попасть в объектники модуля через файл верхнего уровня модуля.
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Log.h"

namespace AlliedRaces
{
    constexpr uint8 RACE_NIGHTBORNE = 27;

    class nightborne_player_bootstrap : public PlayerScript
    {
    public:
        nightborne_player_bootstrap() : PlayerScript("nightborne_player_bootstrap") { }

        void OnCreate(Player* player) override
        {
            if (!player || player->GetRace() != RACE_NIGHTBORNE)
                return;

            TC_LOG_INFO("scripts", "Nightborne created: guid={} name={} class={} area={}",
                        player->GetGUID().ToString(), player->GetName(),
                        uint32(player->GetClass()), player->GetAreaId());
        }
    };
}

void AddSC_AlliedRaces()
{
    new AlliedRaces::nightborne_player_bootstrap();
}
