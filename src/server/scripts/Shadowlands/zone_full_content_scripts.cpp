/*
 * Full content Midnight — C++ реализации скриптов контента кампаний/классов/Midnight.
 * Регион: Shadowlands. Сгенерировано build_all_content_midnight.py 2026_12_27.
 * Репозиторий TrinityCore2 не изменялся.
 */

#include "CreatureAI.h"
#include "CreatureAIImpl.h"
#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace Scripts::Shadowlands::FullContent
{
struct npc_highlord_darion_mograine_165918 : public ScriptedAI
{
    explicit npc_highlord_darion_mograine_165918(Creature* creature) : ScriptedAI(creature) { }
};

struct npc_lady_jaina_proudmoore_166980 : public ScriptedAI
{
    explicit npc_lady_jaina_proudmoore_166980(Creature* creature) : ScriptedAI(creature) { }
};

}

void AddSC_full_content_Shadowlands()
{
    using namespace Scripts::Shadowlands::FullContent;

    RegisterCreatureAI(npc_highlord_darion_mograine_165918);
    RegisterCreatureAI(npc_lady_jaina_proudmoore_166980);
}
