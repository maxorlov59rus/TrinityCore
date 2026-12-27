/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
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
// Lightspire Spear (item 237140) -> spell 1221692 "Lightspire Spear"
// 12.0.1: AoE 2 yd, 15 Holy damage, -20% current health, -20% damage dealt for 1 min.
// Spell effect #1 is a server-side dummy; effect #2 provides the debuff aura.

#include "CellImpl.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "Unit.h"

#include <list>

namespace
{
    constexpr uint32 SPELL_LIGHTSPIRE_SPEAR = 1221692; // CLIENT-CONFIRMED (wowhead)
    constexpr uint32 SPELL_LIGHTSPIRE_AURA  = SPELL_LIGHTSPIRE_SPEAR; // CLIENT-SESSION: verify separate ID if any
    constexpr uint32 SPEAR_HOLY_DAMAGE      = 15;      // 12.0.1
    constexpr float  SPEAR_HEALTH_PCT       = 20.0f;   // % of CURRENT health — CLIENT-SESSION: verify max vs current
    constexpr float  SPEAR_AOE_RADIUS       = 2.0f;

    class spell_lightspire_spear : public SpellScript
    {
        PrepareSpellScript(spell_lightspire_spear);

        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ SPELL_LIGHTSPIRE_SPEAR });
        }

        void HandleCast()
        {
            // The triggered recast used to apply the debuff re-enters the script.
            // Only the original player-use cast deals damage/health loss.
            if (GetSpell()->IsTriggered())
                return;

            Unit* caster = GetCaster();
            if (!caster)
                return;

            std::list<Unit*> targets;
            Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(caster, caster, SPEAR_AOE_RADIUS);
            Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(caster, targets, check);
            Cell::VisitAllObjects(caster, searcher, SPEAR_AOE_RADIUS);

            for (Unit* target : targets)
            {
                if (!target || target == caster || !target->IsAlive())
                    continue;

                Unit::DealDamage(caster, target, SPEAR_HOLY_DAMAGE,
                    nullptr, SPELL_DIRECT_DAMAGE, SPELL_SCHOOL_MASK_HOLY);

                if (!target->IsAlive())
                    continue;

                if (uint32 healthPctDamage = uint32(target->GetHealth() * SPEAR_HEALTH_PCT / 100.0f))
                    Unit::DealDamage(caster, target, healthPctDamage,
                        nullptr, SPELL_DIRECT_DAMAGE, SPELL_SCHOOL_MASK_HOLY);

                if (target->IsAlive() && !target->HasAura(SPELL_LIGHTSPIRE_AURA))
                    caster->CastSpell(target, SPELL_LIGHTSPIRE_AURA, TRIGGERED_FULL_MASK);
            }
        }

        void Register() override
        {
            OnCast += SpellCastFn(spell_lightspire_spear::HandleCast);
        }
    };
}

void AddSC_parhelion_plaza_spells()
{
    RegisterSpellScript(spell_lightspire_spear);
}