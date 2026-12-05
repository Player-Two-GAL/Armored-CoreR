/* Read one bounded integer from the game's flat settings file.
 * Unknown keys/comments are ignored; malformed or duplicate values retain
 * the caller's fallback. No SDL dependency, allocation, or locale parsing. */
#ifndef ACR_SETTINGS_VALUE_H
#define ACR_SETTINGS_VALUE_H
#include <string.h>

static inline int settings_space(char c) { return c == ' ' || c == '\t'; }

static inline int settings_value(const char *text, const char *key, int fallback, int lo, int hi) {
    if (!text || !key || !*key || lo < 0 || hi < lo) return fallback;
    const size_t k = strlen(key);
    int found = 0, result = fallback;
    for (const char *p = text; *p;) {
        const char *end = strchr(p, '\n');
        if (!end) end = p + strlen(p);
        const char *v = p;
        while (v < end && settings_space(*v)) ++v;
        if ((size_t)(end - v) >= k && !memcmp(v, key, k) &&
            ((size_t)(end - v) == k || settings_space(v[k]) || v[k] == '=')) {
            if (found++) return fallback;
            v += k;
            while (v < end && settings_space(*v)) ++v;
            if (v == end || *v++ != '=') return fallback;
            while (v < end && settings_space(*v)) ++v;
            if (v == end || *v < '0' || *v > '9') return fallback;
            int x = 0;
            do {
                const int d = *v++ - '0';
                if (x > hi / 10 || (x == hi / 10 && d > hi % 10)) return fallback;
                x = x * 10 + d;
            } while (v < end && *v >= '0' && *v <= '9');
            while (v < end && settings_space(*v)) ++v;
            if (v < end && *v != '#' && !(*v == '\r' && v + 1 == end)) return fallback;
            if (x < lo) return fallback;
            result = x;
        }
        p = *end ? end + 1 : end;
    }
    return result;
}
#endif
