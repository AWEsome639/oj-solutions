// UOJ #45 【清华集训2014】虫逢
// 标准 IO + main。随机探针筛选 + 精确交集验证 + 全量回退。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <cassert>

static const int MAXN = 16900;   // N <= 16900
static const int MAXL = 130;     // L <= 130

// ---------------- 极速读入 ----------------
static char  *ibuf = 0;
static size_t ipos = 0, ilen = 0;

static void readAll() {
    size_t cap = (size_t)1 << 25;             // 32 MiB 起步，最大输入 17.6 MiB
    ibuf = (char *)malloc(cap);
    size_t got = 0;
    for (;;) {
        if (got == cap) {                     // 兜底：超预期则扩容（防御性）
            assert(cap < ((size_t)1 << 30));
            cap <<= 1;
            ibuf = (char *)realloc(ibuf, cap);
        }
        size_t r = fread(ibuf + got, 1, cap - got, stdin);
        if (r == 0) break;
        got += r;
    }
    ilen = got;
}
static inline void skipWS() {
    while (ipos < ilen && (unsigned char)ibuf[ipos] <= ' ') ++ipos;
}
static inline int readInt() {
    skipWS();
    int s = 1, x = 0;
    if (ipos < ilen && ibuf[ipos] == '-') { s = -1; ++ipos; }
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0'); ++ipos;
    }
    return x * s;
}
// 读一个 4 字符基因，打包成 uint32（每字节 <= 127，故永不为 0xFFFFFFFF）
static inline uint32_t readGene4() {
    skipWS();
    assert(ipos + 4 <= ilen);
    uint32_t k = 0;
    for (int i = 0; i < 4; ++i) {
        k |= (uint32_t)(unsigned char)ibuf[ipos++] << (8 * i);
    }
    return k;
}

// ---------------- 基因字符串 -> 编号 ----------------
static const int HBITS = 17, HSIZE = 1 << HBITS;
static uint32_t hkey[HSIZE];
static int      hval[HSIZE];
static int      gcnt = 0;

static inline int geneId(uint32_t k) {
    uint32_t h = (k * 2654435761u) >> (32 - HBITS);
    for (;;) {
        if (hkey[h] == k) return hval[h];
        if (hkey[h] == 0xFFFFFFFFu) { hkey[h] = k; hval[h] = gcnt++; return gcnt - 1; }
        h = (h + 1) & (HSIZE - 1);
    }
}

// ---------------- RNG（固定种子，确定性可复现） ----------------
static uint64_t rngState = 0x9E3779B97F4A7C15ULL;
static inline uint64_t rnd64() {
    rngState ^= rngState << 13;
    rngState ^= rngState >> 7;
    rngState ^= rngState << 17;
    return rngState;
}

int main() {
    readAll();
    int N = readInt(), M = readInt(), L = readInt();
    assert(N >= 1 && N <= MAXN && L >= 2 && L <= MAXL && M >= 1);
    int nG = 2 * N;

    int *garr = (int *)malloc((size_t)nG * L * sizeof(int));  // 定长 stride L
    int *glen = (int *)malloc((size_t)nG * sizeof(int));
    memset(hkey, 0xFF, sizeof(hkey));

    for (int i = 0; i < nG; ++i) {
        int *a = garr + (size_t)i * L;
        for (int j = 0; j < L; ++j) a[j] = geneId(readGene4());
        std::sort(a, a + L);
        int n = (int)(std::unique(a, a + L) - a);
        assert(n <= L);            // 题目为「集合」；正常数据 n == L，防御性去重
        glen[i] = n;
    }
    assert(gcnt <= M);             // 基因库大小 M

    // 倒排索引：gene -> 含它的基因组列表
    int *cntGene = (int *)calloc((size_t)gcnt + 2, sizeof(int));
    int *goff = (int *)malloc(((size_t)gcnt + 2) * sizeof(int));
    for (int i = 0; i < nG; ++i) {
        const int *a = garr + (size_t)i * L;
        for (int j = 0; j < glen[i]; ++j) ++cntGene[a[j]];
    }
    goff[0] = 0;
    for (int g = 0; g <= gcnt; ++g) goff[g + 1] = goff[g] + cntGene[g];
    int *inv = (int *)malloc((size_t)goff[gcnt + 1] * sizeof(int));
    {
        int *cur = (int *)malloc(((size_t)gcnt + 2) * sizeof(int));
        memcpy(cur, goff, ((size_t)gcnt + 2) * sizeof(int));
        for (int i = 0; i < nG; ++i) {
            const int *a = garr + (size_t)i * L;
            for (int j = 0; j < glen[i]; ++j) inv[cur[a[j]]++] = i;
        }
        free(cur);
    }

    free(ibuf);                    // 17.6 MiB 还给系统

    // ---------------- 探针 ----------------
    const int T = (L < 16 ? L : 16);
    const int TH = (T / 4 > 2 ? T / 4 : 2);   // t=16 -> 4

    int *cnt = (int *)calloc((size_t)nG, sizeof(int));
    int *touched = (int *)malloc((size_t)nG * sizeof(int));
    int *mark = (int *)calloc((size_t)gcnt + 2, sizeof(int));
    int *ans = (int *)malloc((size_t)nG * sizeof(int));
    int stamp = 0;

    int probe[16];
    int nFallback = 0;
    (void)nFallback;

    for (int i = 0; i < nG; ++i) {
        const int *ai = garr + (size_t)i * L;
        const int li = glen[i];
        int t = (T < li ? T : li);

        // 随机选 t 个互不相同的探针位置
        int pn = 0;
        while (pn < t) {
            int p = (int)(rnd64() % (uint64_t)li);
            bool dup = false;
            for (int q = 0; q < pn; ++q) if (probe[q] == p) { dup = true; break; }
            if (!dup) probe[pn++] = p;
        }

        int nt = 0;
        for (int q = 0; q < t; ++q) {
            int g = ai[probe[q]];
            for (int k = goff[g], e = goff[g + 1]; k < e; ++k) {
                int j = inv[k];
                if (cnt[j] == 0) touched[nt++] = j;
                ++cnt[j];
            }
        }

        int found = -1;
        // 精确交集（mark 戳法，260 次访问）
        ++stamp;
        for (int j2 = 0; j2 < li; ++j2) mark[ai[j2]] = stamp;
        for (int q = 0; q < nt; ++q) {
            int j = touched[q];
            if (cnt[j] < TH) continue;
            int c = 0;
            const int *aj = garr + (size_t)j * L;
            for (int k = 0; k < glen[j]; ++k) if (mark[aj[k]] == stamp) ++c;
            if (c == L / 2) { found = j; break; }
        }

        if (found < 0) {
            // 全量回退：本质是精确交集计数，保证正确性
            ++nFallback;
            for (int q = 0; q < nt; ++q) cnt[touched[q]] = 0;   // 先清掉探针计数，避免重复计
            nt = 0;
            for (int q = 0; q < li; ++q) {
                int g = ai[q];
                for (int k = goff[g], e = goff[g + 1]; k < e; ++k) {
                    int j = inv[k];
                    if (cnt[j] == 0) touched[nt++] = j;
                    ++cnt[j];
                }
            }
            int best = -1, bestc = -1;
            for (int q = 0; q < nt; ++q) {
                int j = touched[q];
                if (cnt[j] > bestc) { bestc = cnt[j]; best = j; }
                if (cnt[j] == L / 2 && j != i) { best = j; bestc = cnt[j]; break; }
            }
            found = (best == i ? -1 : best);
            assert(bestc == L / 2 || bestc < L / 2);
        }
        ans[i] = found;

        // 清空
        for (int q = 0; q < nt; ++q) cnt[touched[q]] = 0;
    }

#ifdef U45_STATS
    fprintf(stderr, "[stats] fallback genomes = %d / %d, genes = %d\n", nFallback, nG, gcnt);
#endif

    // ---------------- 输出 ----------------
    {
        size_t cap = (size_t)nG * 8 + 16;
        char *ob = (char *)malloc(cap);
        size_t o = 0;
        for (int i = 0; i < nG; ++i) {
            int v = ans[i] + 1;
            assert(v >= 1 && v <= nG);
            char tmp[12]; int tl = 0;
            if (v == 0) tmp[tl++] = '0';
            while (v > 0) { tmp[tl++] = (char)('0' + v % 10); v /= 10; }
            while (tl > 0) ob[o++] = tmp[--tl];
            ob[o++] = '\n';
        }
        fwrite(ob, 1, o, stdout);
    }
    return 0;
}
