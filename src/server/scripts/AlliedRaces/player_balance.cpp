/*
 * Project Aurora for Trinity Core — 2026. Авторские права защищены.
 * Custom/player_balance.cpp — усиление игрока относительно мобов.
 *
 * Мобы ослабляются штатными Rate.Creature.* в worldserver.conf, а игрок
 * усиливается этим модулем: множители к исходящему урону и лечению.
 *
 * Конфиг (worldserver.conf):
 *   Balance.Enable        = 0|1
 *   Balance.PlayerDamage  = 1.0  (1.25 = +25% урона игрока)
 *   Balance.PlayerHealing = 1.0  (1.15 = +15% лечения игрока)
 */

#include "ScriptMgr.h"
#include "Config.h"
#include "Player.h"
#include "Unit.h"

namespace
{
    class player_balance_script : public UnitScript
    {
    public:
        player_balance_script() : UnitScript("player_balance_script") { }

        void OnDamage(Unit* attacker, Unit* victim, uint32& damage) override
        {
            if (!attacker || !victim || !damage)
                return;

            if (!attacker->IsPlayer())
                return;

            float const mult = sConfigMgr->GetFloatDefault("Balance.PlayerDamage", 1.0f);
            if (mult <= 0.0f || mult == 1.0f)
                return;

            damage = uint32(float(damage) * mult);
        }

        void OnHeal(Unit* healer, Unit* receiver, uint32& gain) override
        {
            if (!healer || !receiver || !gain)
                return;

            if (!healer->IsPlayer())
                return;

            float const mult = sConfigMgr->GetFloatDefault("Balance.PlayerHealing", 1.0f);
            if (mult <= 0.0f || mult == 1.0f)
                return;

            gain = uint32(float(gain) * mult);
        }
    };
}

void AddSC_PlayerBalance()
{
    if (!sConfigMgr->GetBoolDefault("Balance.Enable", false))
        return;

    new player_balance_script();
}
