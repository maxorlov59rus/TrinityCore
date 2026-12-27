/*
 * Full content Midnight — C++ реализации скриптов контента кампаний/классов/Midnight.
 * Регион: QuelThalas. Сгенерировано build_all_content_midnight.py 2026_12_27.
 * Репозиторий TrinityCore2 не изменялся.
 */

#include "CreatureAI.h"
#include "CreatureAIImpl.h"
#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace Scripts::QuelThalas::FullContent
{
struct npc_midnight_alleria : public ScriptedAI
{
    explicit npc_midnight_alleria(Creature* creature) : ScriptedAI(creature) { }
};

struct npc_midnight_lorthemar : public ScriptedAI
{
    explicit npc_midnight_lorthemar(Creature* creature) : ScriptedAI(creature) { }
};

}

void AddSC_full_content_QuelThalas()
{
    using namespace Scripts::QuelThalas::FullContent;

    RegisterCreatureAI(npc_midnight_alleria);
    RegisterCreatureAI(npc_midnight_lorthemar);
}
