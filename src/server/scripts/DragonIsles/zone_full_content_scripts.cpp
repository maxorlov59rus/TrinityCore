/*
 * Full content Midnight — C++ реализации скриптов контента кампаний/классов/Midnight.
 * Регион: DragonIsles. Сгенерировано build_all_content_midnight.py 2026_12_27.
 * Репозиторий TrinityCore2 не изменялся.
 */

#include "CreatureAI.h"
#include "CreatureAIImpl.h"
#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace Scripts::DragonIsles::FullContent
{
struct boss_primal_tsunami : public ScriptedAI
{
    explicit boss_primal_tsunami(Creature* creature) : ScriptedAI(creature) { }
};

struct npc_caretaker_azkra190155 : public ScriptedAI
{
    explicit npc_caretaker_azkra190155(Creature* creature) : ScriptedAI(creature) { }
};

}

void AddSC_full_content_DragonIsles()
{
    using namespace Scripts::DragonIsles::FullContent;

    RegisterCreatureAI(boss_primal_tsunami);
    RegisterCreatureAI(npc_caretaker_azkra190155);
}
