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
#include "ScriptMgr.h"
#include "SpellScript.h"

enum WrackingPainCreatures
{
    NPC_CRIMSON_CABALIST       = 169196,
    NPC_CRIMSON_CABALIST_ALT   = 169470,
};

// 329181 - Wracking Pain: Denathrius strikes players and Cabalists in the direction of his current target.
class spell_wracking_pain : public SpellScript
{
    PrepareSpellScript(spell_wracking_pain);

    static bool IsValidVictim(WorldObject* object)
    {
        Unit* unit = object ? object->ToUnit() : nullptr;
        if (!unit || !unit->IsAlive())
            return false;

        if (unit->IsPlayer())
            return true;

        return unit->GetEntry() == NPC_CRIMSON_CABALIST || unit->GetEntry() == NPC_CRIMSON_CABALIST_ALT;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object) { return !IsValidVictim(object); });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_wracking_pain::FilterTargets, EFFECT_0, TARGET_UNIT_RECT_CASTER);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_wracking_pain::FilterTargets, EFFECT_1, TARGET_UNIT_RECT_CASTER_ENEMY);
    }
};

void AddSC_spell_wracking_pain()
{
    RegisterSpellScript(spell_wracking_pain);
}
