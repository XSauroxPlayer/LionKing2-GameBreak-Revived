/* The game's keys, HKLM\Software\Disney Interactive\SPAGIT and ...\Engine, kept in our ini instead of the registry.
   SPAGIT\Paths and InstallType say where the data is: always the game folder, wherever it is.
   The game opens its keys for reading only, and then writes unlocked levels and chosen controls through them
   (FUN_0046af40): Windows 95 and 98 let it, every later Windows refuses, so nothing was ever kept (and a refused
   change of the controls is a fatal error for the game). Here the writes go to the ini.
   Only SPAGIT.exe's imports are hooked: every other key still goes to the Windows registry. */
#include "dd.h"
#include <stdlib.h>
#include <stdio.h>

#define ROOT_PATH "Software\\Disney Interactive\\"
#define KEY_TAG 0x4C4B3200u         /* handle values of ours, never real ones: the tag + an index in g_paths */

static char g_ini[MAX_PATH], g_dir[MAX_PATH];
static char g_paths[64][80];        /* the keys opened so far: "SPAGIT", "SPAGIT\Cub"... */
static int g_npaths;

static LSTATUS (WINAPI *real_RegOpenKeyExA)(HKEY, LPCSTR, DWORD, REGSAM, PHKEY);
static LSTATUS (WINAPI *real_RegQueryValueExA)(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
static LSTATUS (WINAPI *real_RegSetValueExA)(HKEY, LPCSTR, DWORD, DWORD, const BYTE *, DWORD);
static LSTATUS (WINAPI *real_RegCloseKey)(HKEY);

/* What the installer wrote: the game reads some of these without a default of its own, and changes only values that
   already exist. */
static const struct { const char *section, *name, *value; } defaults[] = {
    { "Cub", "HighestLevelUnlocked", "1" },    { "Cub", "NumBonusLevels", "0" },
    { "Cub", "PlayerLeftDevice", "0" },        { "Cub", "PlayerRightDevice", "0" },
    { "Conga", "HighestLevelUnlocked", "1" },  { "Conga", "NumBonusLevels", "0" },
    { "Conga", "PlayerLeftDevice", "0" },      { "Conga", "PlayerRightDevice", "0" },
    { "Paddle", "HighestLevelUnlocked", "1" }, { "Paddle", "NumBonusLevels", "0" },
    { "Paddle", "PlayerLeftDevice", "0" },     { "Paddle", "PlayerRightDevice", "0" },
    { "Swamp", "HighestLevelUnlocked", "1" },  { "Swamp", "NumBonusLevels", "0" },
    { "Swamp", "PlayerLeftDevice", "0" },      { "Swamp", "PlayerRightDevice", "2" },
};

static const char *path_of(HKEY key)
{
    ULONG_PTR i = (ULONG_PTR)key - KEY_TAG;
    return i < (ULONG_PTR)g_npaths ? g_paths[i] : NULL;
}

static LSTATUS WINAPI my_RegOpenKeyExA(HKEY root, LPCSTR sub, DWORD opts, REGSAM sam, PHKEY out)
{
    char path[sizeof g_paths[0]];
    const char *parent = path_of(root);
    if (parent)
        snprintf(path, sizeof path, sub && *sub ? "%s\\%s" : "%s", parent, sub);
    else if (root == HKEY_LOCAL_MACHINE && sub && !_strnicmp(sub, ROOT_PATH, sizeof ROOT_PATH - 1))
        snprintf(path, sizeof path, "%s", sub + sizeof ROOT_PATH - 1);
    else
        return real_RegOpenKeyExA(root, sub, opts, sam, out);
    int i = 0;
    while (i < g_npaths && lstrcmpiA(g_paths[i], path)) i++;
    if (i == ARRAYSIZE(g_paths)) return ERROR_FILE_NOT_FOUND;
    if (i == g_npaths) lstrcpyA(g_paths[g_npaths++], path);
    *out = (HKEY)(ULONG_PTR)(KEY_TAG + i);
    return ERROR_SUCCESS;
}

/* "SPAGIT\Cub" is section [Cub] of the ini, "Engine\Debug" is [Engine\Debug]. */
static const char *section_of(const char *path)
{
    if (!lstrcmpiA(path, "SPAGIT")) return "Game";
    return _strnicmp(path, "SPAGIT\\", 7) ? path : path + 7;
}

static BOOL get_value(const char *path, const char *name, char *v, DWORD size)
{
    if (!lstrcmpiA(path, "SPAGIT") && !lstrcmpiA(name, "InstallType")) {
        lstrcpyA(v, "Maximum");
        return TRUE;
    }
    if (!lstrcmpiA(path, "SPAGIT\\Paths")) {
        const char *rest = !lstrcmpiA(name, "Local") ? "" : !lstrcmpiA(name, "CD") || !lstrcmpiA(name, "LocalCD") ? "ScenesIT\\"
                           : !lstrcmpiA(name, "Global") ? "ScenesIT\\Global\\" : NULL;
        if (rest) snprintf(v, size, "%s\\%s", g_dir, rest);
        return rest != NULL;
    }
    const char *section = section_of(path), *def = "";
    for (int i = 0; i < ARRAYSIZE(defaults); i++)
        if (!lstrcmpiA(section, defaults[i].section) && !lstrcmpiA(name, defaults[i].name)) def = defaults[i].value;
    GetPrivateProfileStringA(section, name, def, v, size, g_ini);
    return v[0] != 0;
}

static LSTATUS WINAPI my_RegQueryValueExA(HKEY key, LPCSTR name, LPDWORD reserved, LPDWORD type, LPBYTE data, LPDWORD size)
{
    const char *path = path_of(key);
    if (!path) return real_RegQueryValueExA(key, name, reserved, type, data, size);
    char v[MAX_PATH + 32], *end;
    if (!name || !get_value(path, name, v, sizeof v)) {
        log_debug("settings: %s\\%s: none", path, name ? name : "");
        return ERROR_FILE_NOT_FOUND;
    }
    DWORD number = strtoul(v, &end, 10), have = *end ? lstrlenA(v) + 1 : sizeof number;
    log_debug("settings: %s\\%s = %s", path, name, v);
    if (type) *type = *end ? REG_SZ : REG_DWORD;
    if (data) {
        if (!size || *size < have) {
            if (size) *size = have;
            return ERROR_MORE_DATA;
        }
        memcpy(data, *end ? (void *)v : (void *)&number, have);
    }
    if (size) *size = have;
    return ERROR_SUCCESS;
}

static LSTATUS WINAPI my_RegSetValueExA(HKEY key, LPCSTR name, DWORD res, DWORD type, const BYTE *data, DWORD size)
{
    const char *path = path_of(key);
    if (!path) return real_RegSetValueExA(key, name, res, type, data, size);
    if (!name || type != REG_DWORD || !data || size < 4) return ERROR_INVALID_PARAMETER;
    DWORD number;
    memcpy(&number, data, sizeof number);
    char v[16];
    wsprintfA(v, "%lu", number);
    if (!WritePrivateProfileStringA(section_of(path), name, v, g_ini))
        log_line("settings: %s\\%s := %s NOT saved, error %lu", path, name, v, GetLastError());
    else
        log_line("settings: %s\\%s := %s", path, name, v);
    return ERROR_SUCCESS;       /* never an error for the game: for the controls it would be fatal */
}

static LSTATUS WINAPI my_RegCloseKey(HKEY key)
{
    return path_of(key) ? ERROR_SUCCESS : real_RegCloseKey(key);
}

void registry_install_hooks(HMODULE mod, const char *dir, const char *ini)
{
    lstrcpynA(g_dir, dir, MAX_PATH);
    lstrcpynA(g_ini, ini, MAX_PATH);
    hook_iat(mod, "advapi32.dll", "RegOpenKeyExA", my_RegOpenKeyExA, (void **)&real_RegOpenKeyExA);
    hook_iat(mod, "advapi32.dll", "RegQueryValueExA", my_RegQueryValueExA, (void **)&real_RegQueryValueExA);
    hook_iat(mod, "advapi32.dll", "RegSetValueExA", my_RegSetValueExA, (void **)&real_RegSetValueExA);
    hook_iat(mod, "advapi32.dll", "RegCloseKey", my_RegCloseKey, (void **)&real_RegCloseKey);
}
