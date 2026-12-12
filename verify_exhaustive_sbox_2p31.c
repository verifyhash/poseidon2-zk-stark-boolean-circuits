/*
 * verify_exhaustive_sbox_2p31.c
 *
 * Standalone zero-dependency C/OpenMP exhaustive verifier for all 6 31-bit
 * Poseidon2 zero-NOT {AND, XOR, XNOR} S-box Boolean circuits in circuits/:
 *   - m31_sbox5       (min_and, min_ad) : x^5 mod (2^31 - 1)          [all 2,147,483,647 field elements]
 *   - koalabear_sbox3 (min_and, min_ad) : x^3 mod (2^31 - 2^24 + 1)   [all 2,130,706,433 field elements]
 *   - babybear_sbox7  (min_and, min_ad) : x^7 mod (2^31 - 2^27 + 1)   [all 2,013,265,921 field elements]
 *
 * Evaluates EVERY SINGLE canonical element x in [0, p - 1] (12,582,912,002 total
 * evaluations across all 6 circuits) via 256-way SIMD bit-parallel execution +
 * OpenMP, proving 0 errors and exact bit-for-bit min_and === min_ad equivalence.
 *
 * Build & run:
 *   gcc -O3 -march=native -fopenmp verify_exhaustive_sbox_2p31.c -o verify_exhaustive_sbox_2p31
 *   ./verify_exhaustive_sbox_2p31
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <glob.h>
#include <omp.h>

typedef uint64_t v4u64 __attribute__((vector_size(32)));

typedef struct { uint8_t op; int32_t out, a, b; } Gate;
typedef struct { int n_in, n_out, n_wires, n_gates; int out_idx[31]; Gate *gates; } Circuit;
typedef struct { char name[32]; int idx; } WireEntry;
typedef struct { WireEntry *tab; int cap; } WireMap;

static uint32_t fnv1a(const char *s) {
    uint32_t h = 2166136261u;
    while (*s) { h ^= (uint8_t)*s++; h *= 16777619u; }
    return h;
}
static void wm_init(WireMap *m, int cap) {
    m->cap = cap;
    m->tab = (WireEntry *)calloc((size_t)cap, sizeof(WireEntry));
    for (int i = 0; i < cap; i++) m->tab[i].idx = -1;
}
static void wm_put(WireMap *m, const char *name, int idx) {
    uint32_t h = fnv1a(name) & (uint32_t)(m->cap - 1);
    while (m->tab[h].idx != -1) h = (h + 1) & (uint32_t)(m->cap - 1);
    strncpy(m->tab[h].name, name, 31); m->tab[h].name[31] = '\0'; m->tab[h].idx = idx;
}
static int wm_get(const WireMap *m, const char *name) {
    uint32_t h = fnv1a(name) & (uint32_t)(m->cap - 1);
    while (m->tab[h].idx != -1) {
        if (strcmp(m->tab[h].name, name) == 0) return m->tab[h].idx;
        h = (h + 1) & (uint32_t)(m->cap - 1);
    }
    return -1;
}

static Circuit parse_slp(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }
    Circuit c; memset(&c, 0, sizeof(c));
    int gcap = 65536;
    c.gates = (Gate *)malloc((size_t)gcap * sizeof(Gate));
    WireMap wm; wm_init(&wm, 131072);
    char line[4096], out_names[31][32];
    int n_out = 0;
    while (fgets(line, sizeof(line), f)) {
        char *p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0' || *p == '\n' || *p == '\r' || *p == '#') continue;
        if (strncmp(p, "Inputs:", 7) == 0) {
            for (char *tok = strtok(p + 7, " \t\r\n"); tok; tok = strtok(NULL, " \t\r\n")) {
                wm_put(&wm, tok, c.n_wires++); c.n_in++;
            }
        } else if (strncmp(p, "Outputs:", 8) == 0) {
            for (char *tok = strtok(p + 8, " \t\r\n"); tok; tok = strtok(NULL, " \t\r\n")) {
                strncpy(out_names[n_out++], tok, 31);
            }
            c.n_out = n_out;
        } else {
            char op_s[16], o_s[32], a_s[32], b_s[32];
            if (sscanf(p, "%15s %31s %31s %31s", op_s, o_s, a_s, b_s) != 4) exit(1);
            uint8_t op = (strcmp(op_s, "AND") == 0) ? 0 : (strcmp(op_s, "XOR") == 0) ? 1 : 2;
            int ia = wm_get(&wm, a_s), ib = wm_get(&wm, b_s);
            if (ia < 0 || ib < 0) exit(1);
            int io = c.n_wires++; wm_put(&wm, o_s, io);
            if (c.n_gates == gcap) { gcap *= 2; c.gates = (Gate *)realloc(c.gates, (size_t)gcap * sizeof(Gate)); }
            c.gates[c.n_gates++] = (Gate){op, io, ia, ib};
        }
    }
    fclose(f);
    if (c.n_in != 31 || c.n_out != 31) exit(1);
    for (int i = 0; i < 31; i++) c.out_idx[i] = wm_get(&wm, out_names[i]);
    free(wm.tab);
    return c;
}

static inline void transpose32(uint32_t a[32]) {
    for (int j = 16; j > 0; j >>= 1) {
        uint32_t m = (j == 16) ? 0x0000FFFFu : (j == 8) ? 0x00FF00FFu :
                     (j == 4)  ? 0x0F0F0F0Fu : (j == 2) ? 0x33333333u : 0x55555555u;
        for (int k = 0; k < 32; k = (k + j + 1) & ~j) {
            uint32_t t = ((a[k] >> j) ^ a[k + j]) & m;
            a[k + j] ^= t; a[k] ^= (t << j);
        }
    }
}

static inline uint32_t pow_mod_u32(uint32_t x, int deg, uint32_t p) {
    uint64_t x1 = x;
    uint64_t x2 = (x1 * x1) % p;
    if (deg == 3) return (uint32_t)((x2 * x1) % p);
    uint64_t x4 = (x2 * x2) % p;
    if (deg == 5) return (uint32_t)((x4 * x1) % p);
    uint64_t x3 = (x2 * x1) % p;
    return (uint32_t)((x4 * x3) % p);
}

static uint64_t verify_sbox(const char *path, uint32_t p, int deg) {
    double t0 = omp_get_wtime();
    Circuit c = parse_slp(path);
    const uint64_t n_batches = ((uint64_t)p + 255ULL) >> 8;
    const v4u64 v_all1 = {~0ULL, ~0ULL, ~0ULL, ~0ULL};
    const v4u64 v_zero = {0ULL, 0ULL, 0ULL, 0ULL};
    const v4u64 pat[8] = {
        {0xAAAAAAAAAAAAAAAAULL, 0xAAAAAAAAAAAAAAAAULL, 0xAAAAAAAAAAAAAAAAULL, 0xAAAAAAAAAAAAAAAAULL},
        {0xCCCCCCCCCCCCCCCCULL, 0xCCCCCCCCCCCCCCCCULL, 0xCCCCCCCCCCCCCCCCULL, 0xCCCCCCCCCCCCCCCCULL},
        {0xF0F0F0F0F0F0F0F0ULL, 0xF0F0F0F0F0F0F0F0ULL, 0xF0F0F0F0F0F0F0F0ULL, 0xF0F0F0F0F0F0F0F0ULL},
        {0xFF00FF00FF00FF00ULL, 0xFF00FF00FF00FF00ULL, 0xFF00FF00FF00FF00ULL, 0xFF00FF00FF00FF00ULL},
        {0xFFFF0000FFFF0000ULL, 0xFFFF0000FFFF0000ULL, 0xFFFF0000FFFF0000ULL, 0xFFFF0000FFFF0000ULL},
        {0xFFFFFFFF00000000ULL, 0xFFFFFFFF00000000ULL, 0xFFFFFFFF00000000ULL, 0xFFFFFFFF00000000ULL},
        {0ULL, ~0ULL, 0ULL, ~0ULL},
        {0ULL, 0ULL, ~0ULL, ~0ULL},
    };

    uint64_t errs = 0, out_hash = 0;
    uint32_t first_bad = 0, first_got = 0, first_exp = 0;

    #pragma omp parallel
    {
        v4u64 *w = NULL;
        if (posix_memalign((void **)&w, 32, (size_t)c.n_wires * sizeof(v4u64)) != 0) exit(1);
        uint64_t lerrs = 0, lhash = 0;
        uint32_t lbad = 0, lgot = 0, lexp = 0;
        const Gate *gates = c.gates;
        const int ng = c.n_gates;

        #pragma omp for schedule(static)
        for (uint64_t b = 0; b < n_batches; b++) {
            uint32_t base = (uint32_t)(b << 8);
            for (int i = 0; i < 8; i++) w[i] = pat[i];
            for (int i = 8; i < 31; i++) w[i] = ((base >> i) & 1u) ? v_all1 : v_zero;
            for (int g = 0; g < ng; g++) {
                v4u64 va = w[gates[g].a], vb = w[gates[g].b];
                uint8_t op = gates[g].op;
                if (op == 0) w[gates[g].out] = va & vb;
                else if (op == 1) w[gates[g].out] = va ^ vb;
                else w[gates[g].out] = ~(va ^ vb);
            }
            uint32_t ob[32][8];
            for (int bit = 0; bit < 31; bit++) {
                v4u64 v = w[c.out_idx[bit]];
                memcpy(ob[bit], &v, 32);
            }
            memset(ob[31], 0, 32);
            for (int chunk = 0; chunk < 8; chunk++) {
                uint32_t mat[32];
                for (int bit = 0; bit < 32; bit++) mat[bit] = ob[bit][chunk];
                transpose32(mat);
                uint32_t cbase = base + (uint32_t)(chunk << 5);
                for (int k = 0; k < 32; k++) {
                    uint32_t x = cbase + (uint32_t)k;
                    if (x >= p) break;
                    uint32_t got = mat[k];
                    uint32_t exp = pow_mod_u32(x, deg, p);
                    uint64_t mix = ((uint64_t)got << 32) | (uint64_t)x;
                    mix ^= mix >> 30; mix *= 0xBF58476D1CE4E5B9ULL;
                    mix ^= mix >> 27; mix *= 0x94D049BB133111EBULL;
                    lhash ^= mix ^ (mix >> 31);
                    if (got != exp) {
                        if (lerrs == 0) { lbad = x; lgot = got; lexp = exp; }
                        lerrs++;
                    }
                }
            }
        }
        free(w);
        #pragma omp critical
        {
            if (lerrs && errs == 0) { first_bad = lbad; first_got = lgot; first_exp = lexp; }
            errs += lerrs;
            out_hash ^= lhash;
        }
    }

    const char *bn = strrchr(path, '/'); bn = bn ? bn + 1 : path;
    printf("[%s] %-52s | ALL %u elems: errors=%llu | hash=%016llx (%.2fs)\n",
           errs == 0 ? "PASS" : "FAIL", bn, p, (unsigned long long)errs,
           (unsigned long long)out_hash, omp_get_wtime() - t0);
    fflush(stdout);
    free(c.gates);
    if (errs) {
        fprintf(stderr, "ERROR: x=%u got=%u exp=%u\n", first_bad, first_got, first_exp);
        exit(1);
    }
    return out_hash;
}

static char *find_one(const char *pat) {
    glob_t g;
    if (glob(pat, 0, NULL, &g) != 0 || g.gl_pathc != 1) { fprintf(stderr, "Missing %s\n", pat); exit(1); }
    char *s = strdup(g.gl_pathv[0]); globfree(&g); return s;
}

int main(void) {
    const struct { const char *pa; const char *pb; uint32_t p; int deg; const char *name; } specs[3] = {
        {"circuits/m31_sbox5_min_and_*.slp",       "circuits/m31_sbox5_min_ad_*.slp",       2147483647u, 5, "m31_sbox5"},
        {"circuits/koalabear_sbox3_min_and_*.slp", "circuits/koalabear_sbox3_min_ad_*.slp", 2130706433u, 3, "koalabear_sbox3"},
        {"circuits/babybear_sbox7_min_and_*.slp",  "circuits/babybear_sbox7_min_ad_*.slp",  2013265921u, 7, "babybear_sbox7"},
    };
    double t0 = omp_get_wtime();
    for (int i = 0; i < 3; i++) {
        char *pa = find_one(specs[i].pa), *pb = find_one(specs[i].pb);
        uint64_t ha = verify_sbox(pa, specs[i].p, specs[i].deg);
        uint64_t hb = verify_sbox(pb, specs[i].p, specs[i].deg);
        if (ha != hb) { fprintf(stderr, "HASH MISMATCH on %s!\n", specs[i].name); exit(1); }
        printf("  -> [EQUIV] %s min_and === min_ad bit-for-bit identical across all %u field elements!\n", specs[i].name, specs[i].p);
        free(pa); free(pb);
    }
    printf("\nALL 6 31-BIT POSEIDON2 S-BOX CIRCUITS EXHAUSTIVELY PROVEN OVER 12,582,912,002 ELEMENTS (0 ERRORS) in %.2fs!\n",
           omp_get_wtime() - t0);
    return 0;
}
