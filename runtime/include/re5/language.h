#ifndef RE5_LANGUAGE_H
#define RE5_LANGUAGE_H

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/*
 * One language source for the Android runtime, Steamworks compatibility layer
 * and Win32 locale/registry shims. RE5_LANGUAGE is the native project setting;
 * SSELanguage mirrors SmartSteamEmu for compatibility with the original loader.
 */
static inline const char *re5_language_value(void)
{
    const char *value = getenv("RE5_LANGUAGE");
    if (!value || !*value) value = getenv("SSELanguage");
    return value && *value ? value : "English";
}

static inline int re5_language_is_russian(void)
{
    const char *s = re5_language_value();
    static const char russian[] = "russian";
    static const char russia[] = "russia";
    static const char ru[] = "ru";
    size_t n = strlen(s);
    if (n == sizeof(russian) - 1 || n == sizeof(russia) - 1 || n == sizeof(ru) - 1) {
        size_t i = 0;
        while (s[i] && tolower((unsigned char)s[i]) == russian[i]) i++;
        if (i == n && (n == sizeof(russian) - 1 || n == sizeof(ru) - 1)) return 1;
        i = 0;
        while (s[i] && tolower((unsigned char)s[i]) == russia[i]) i++;
        if (i == n && n == sizeof(russia) - 1) return 1;
    }
    return 0;
}

static inline const char *re5_language_steam_name(void)
{
    return re5_language_is_russian() ? "russian" : "english";
}

static inline const char *re5_language_windows_name(void)
{
    return re5_language_is_russian() ? "Russian" : "English";
}

#endif
