/*
 * This file is part of the Avrora Core Project.
 *
 * Example module for the Avrora Module API (port of the AzerothCore module
 * concept to TrinityCore 12.x). It is intentionally minimal: it only verifies
 * that module discovery, generation of AvroraModulesLoader, linking into
 * worldserver and registration through ScriptMgr work.
 */

#include "Log.h"
#include "SharedDefines.h"
#include "ScriptMgr.h"

class AvroraExampleWorldScript : public WorldScript
{
public:
    AvroraExampleWorldScript() : WorldScript("AvroraExampleWorldScript") { }

    void OnStartup() override
    {
        TC_LOG_INFO("server.loading", "Avrora Core: example module loaded (Avrora Module API)");
    }
};

void AddSC_avrora_example()
{
    new AvroraExampleWorldScript();
}
