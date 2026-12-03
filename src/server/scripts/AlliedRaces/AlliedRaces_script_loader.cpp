/*
 * Project Aurora for Trinity Core вЂ” 2026. РђРІС‚РѕСЂСЃРєРёРµ РїСЂР°РІР° Р·Р°С‰РёС‰РµРЅС‹.
 * AlliedRaces/AlliedRaces_script_loader.cpp вЂ” Р»РѕР°РґРµСЂ РјРѕРґСѓР»СЏ AlliedRaces.
 *
 * РЎРєСЂРёРїС‚С‹ РјРѕРґСѓР»СЏ СЃРѕР±РёСЂР°СЋС‚СЃСЏ CollectAndAddSourceFiles РёР· С„Р°Р№Р»РѕРІ РІРµСЂС…РЅРµРіРѕ СѓСЂРѕРІРЅСЏ
 * РєР°С‚Р°Р»РѕРіР° РјРѕРґСѓР»СЏ; СЌС‚РѕС‚ С„Р°Р№Р» РѕР±СЏР·Р°РЅ Р»РµР¶Р°С‚СЊ Р·РґРµСЃСЊ, Р° РЅРµ РІ РїРѕРґРєР°С‚Р°Р»РѕРіРµ, РёРЅР°С‡Рµ
 * AddAlliedRacesScripts() РѕСЃС‚Р°С‘С‚СЃСЏ РЅРµСЂР°Р·СЂРµС€С‘РЅРЅС‹Рј СЃРёРјРІРѕР»РѕРј РїСЂРё Р»РёРЅРєРѕРІРєРµ.
 *
 * Ветка solodungeon: регистрируем только соло-механику и баланс игрока.
 */

void AddSC_SoloDungeon();
void AddSC_PlayerBalance();

void AddAlliedRacesScripts()
{
    AddSC_SoloDungeon();
    AddSC_PlayerBalance();
}