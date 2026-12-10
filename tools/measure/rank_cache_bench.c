/* Offline synthetic rank-cache benchmark. No game data, relay or SDL.
 * Build against either revision's rank implementation, using the same flags. */
#include "acr_gen1_rank.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

static acr_gen1_rank_cache cache;
static char codes[ACR_GEN1_RANK_BUILDS][ACR_GEN1_RANK_CODE];
static char pairs[ACR_GEN1_RANK_RESULTS][2][ACR_GEN1_RANK_CODE];
static acr_gen1_rank_row rows[ACR_GEN1_RANK_BUILDS];
static char ranks[4096];

static double seconds(clock_t start) {
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

int main(void) {
    const int n = ACR_GEN1_RANK_BUILDS, repeats = 20;
    const acr_gen1_rank_key key = {35, 27, 5, 1};
    for (int i = 0; i < n; ++i)
        snprintf(codes[i], sizeof codes[i], "C%03d-TEST", i);
    acr_gen1_rank_cache_read(&cache, NULL, &key);
    const int count = acr_gen1_rank_missing(&cache, (const char (*)[ACR_GEN1_RANK_CODE])codes,
                                            n, pairs, ACR_GEN1_RANK_RESULTS);
    if (count != ACR_GEN1_RANK_RESULTS) return 1;
    clock_t start = clock();
    for (int i = count - 1; i >= 0; --i) {
        acr_gen1_rank_result r = {0};
        memcpy(r.a, pairs[i][0], sizeof r.a);
        memcpy(r.b, pairs[i][1], sizeof r.b);
        r.wins_a = 3; r.ap_a = 210;
        if (!acr_gen1_rank_add(&cache, &r)) return 2;
    }
    const double insert = seconds(start);
    start = clock();
    for (int i = 0; i < repeats; ++i)
        if (acr_gen1_rank_missing(&cache, (const char (*)[ACR_GEN1_RANK_CODE])codes,
                                  n, pairs, ACR_GEN1_RANK_RESULTS) != 0) return 3;
    const double missing = seconds(start);
    start = clock();
    for (int i = 0; i < repeats; ++i)
        acr_gen1_rank_table(&cache, (const char (*)[ACR_GEN1_RANK_CODE])codes, n, rows);
    const double table = seconds(start);
    const size_t len = acr_gen1_rank_ranks_write(rows, n, ranks, sizeof ranks);
    if (len >= sizeof ranks) return 4;
    uint32_t checksum = 2166136261u;
    for (size_t i = 0; i < len; ++i) checksum = (checksum ^ (unsigned char)ranks[i]) * 16777619u;
    for (int i = 0; i < n; ++i)
        if (rows[i].rank != i + 1 || rows[i].wins != n - i - 1 ||
            rows[i].losses != i || rows[i].unrated || rows[i].draws != 0) return 5;
    printf("builds=%d matches=%d repeats=%d rank_checksum=%08lx\n", n, count, repeats, (unsigned long)checksum);
    printf("reverse_insert_cpu_s=%.6f full_missing_cpu_s=%.6f standings_cpu_s=%.6f\n", insert, missing, table);
    return 0;
}
