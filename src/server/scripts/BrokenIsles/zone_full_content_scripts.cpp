/*
 * Full content Midnight — C++ реализации скриптов контента кампаний/классов/Midnight.
 * Регион: BrokenIsles. Сгенерировано build_all_content_midnight.py 2026_12_27.
 * Репозиторий TrinityCore2 не изменялся.
 */

#include "CreatureAI.h"
#include "CreatureAIImpl.h"
#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace Scripts::BrokenIsles::FullContent
{
struct boss_dargrul_the_underking : public ScriptedAI
{
    explicit boss_dargrul_the_underking(Creature* creature) : ScriptedAI(creature) { }
};

struct boss_odyn_hov : public ScriptedAI
{
    explicit boss_odyn_hov(Creature* creature) : ScriptedAI(creature) { }
};

struct boss_shade_of_xavius : public ScriptedAI
{
    explicit boss_shade_of_xavius(Creature* creature) : ScriptedAI(creature) { }
};

struct boss_warlord_parjesh : public ScriptedAI
{
    explicit boss_warlord_parjesh(Creature* creature) : ScriptedAI(creature) { }
};

struct boss_wrath_of_azshara : public ScriptedAI
{
    explicit boss_wrath_of_azshara(Creature* creature) : ScriptedAI(creature) { }
};

struct boss_xavius : public ScriptedAI
{
    explicit boss_xavius(Creature* creature) : ScriptedAI(creature) { }
};

}

void AddSC_full_content_BrokenIsles()
{
    using namespace Scripts::BrokenIsles::FullContent;

    RegisterCreatureAI(boss_dargrul_the_underking);
    RegisterCreatureAI(boss_odyn_hov);
    RegisterCreatureAI(boss_shade_of_xavius);
    RegisterCreatureAI(boss_warlord_parjesh);
    RegisterCreatureAI(boss_wrath_of_azshara);
    RegisterCreatureAI(boss_xavius);
}
