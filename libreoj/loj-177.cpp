// LOJ 177 生成子群阶数
// Schreier-Sims（增量式）。基取 0..n-1。
// gens[i] = 强生成元中 "首次移动的基点在 i 或之后" 的那些，即固定 base[0..i-1] 的 SGS 元素。
// orbList[i] = base[i] 在该子群下的轨道，tr[i][x] 把 base[i] 送到 x，itr 为其逆。
// sift：用横向元逐层约化；某层轨道不闭合 => 该元素加入所有 <= 该层的 gens，
// 扩轨道后再用 Schreier 引理 (tr[g(beta)]^-1 * g * tr[beta]) 往下一层送。
// 阶数 = 各层轨道长度之积（big integer，10^9 进制）。
#include <cstdio>
#include <cstring>
#include <vector>
#include <deque>
using namespace std;

static const int MAXG = 2400;   // 每层强生成元上限（n<=50 时足够）
struct Perm { int a[52]; };

static int n, m;
static vector<Perm> gens[52];
static vector<char> inorb[52];
static vector<int> orbList[52];
static Perm tr[52][52];    // tr[level][point]
static Perm itr[52][52];
static int procGen[52], procPts[52];
static deque<int> workq;
static Perm tmpG[52];

static inline void composeInto(Perm &r, const Perm &a, const Perm &b) { // r = a o b
    for (int i = 0; i < n; i++) r.a[i] = a.a[b.a[i]];
}
static inline void invInto(Perm &r, const Perm &a) {
    for (int i = 0; i < n; i++) r.a[a.a[i]] = i;
}

static void siftAdd(int L, const Perm &g0);

static void extendOrbit(int i) {
    bool changed = true;
    while (changed) {
        changed = false;
        int sz = (int)orbList[i].size();
        int gsz = (int)gens[i].size();
        for (int p = 0; p < sz; p++) {
            int y = orbList[i][p];
            for (int gi = 0; gi < gsz; gi++) {
                Perm g = gens[i][gi];
                int z = g.a[y];
                if (!inorb[i][z]) {
                    inorb[i][z] = 1;
                    orbList[i].push_back(z);
                    // tr[z] = g o tr[y]
                    Perm &tz = tr[i][z];
                    const Perm &ty = tr[i][y];
                    for (int k = 0; k < n; k++) tz.a[k] = g.a[ty.a[k]];
                    invInto(itr[i][z], tz);
                    changed = true;
                    sz = (int)orbList[i].size();
                }
            }
        }
    }
}

static void addGen(int j, const Perm &g) {
    for (int i = 0; i <= j; i++) gens[i].push_back(g);
    for (int i = 0; i <= j; i++) {
        extendOrbit(i);
        workq.push_back(i);
    }
}

static void processLevel(int i) {
    for (;;) {
        int g0 = procGen[i], p0 = procPts[i];
        int gsz = (int)gens[i].size(), psz = (int)orbList[i].size();
        if (g0 >= gsz && p0 >= psz) return;
        procGen[i] = gsz;
        procPts[i] = psz;
        for (int gi = g0; gi < gsz; gi++) {
            Perm g = gens[i][gi];
            for (int pi = 0; pi < psz; pi++) {
                int y = orbList[i][pi];
                int z = g.a[y];
                // s = itr[z] o g o tr[y]
                Perm s;
                const Perm &iz = itr[i][z];
                const Perm &ty = tr[i][y];
                for (int k = 0; k < n; k++) s.a[k] = iz.a[g.a[ty.a[k]]];
                siftAdd(i + 1, s);
            }
        }
        for (int pi = p0; pi < psz; pi++) {
            int y = orbList[i][pi];
            for (int gi = 0; gi < gsz; gi++) {
                Perm g = gens[i][gi];
                int z = g.a[y];
                Perm s;
                const Perm &iz = itr[i][z];
                const Perm &ty = tr[i][y];
                for (int k = 0; k < n; k++) s.a[k] = iz.a[g.a[ty.a[k]]];
                siftAdd(i + 1, s);
            }
        }
    }
}

static void siftAdd(int L, const Perm &g0) {
    if (L >= n) return;
    Perm g = g0;
    for (int i = L; i < n; i++) {
        int x = g.a[i];
        if (x == i) continue;
        if (!inorb[i][x]) {
            addGen(i, g);
            return;
        }
        const Perm &iv = itr[i][x];
        Perm ng;
        for (int j = 0; j < n; j++) ng.a[j] = iv.a[g.a[j]];
        g = ng;
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; i++) {
        inorb[i].assign(n, 0);
        orbList[i].clear();
        orbList[i].push_back(i);
        inorb[i][i] = 1;
        for (int j = 0; j < n; j++) tr[i][i].a[j] = j;
        itr[i][i] = tr[i][i];
    }
    vector<Perm> inp;
    for (int k = 0; k < m; k++) {
        Perm p;
        for (int i = 0; i < n; i++) { int v; scanf("%d", &v); p.a[i] = v - 1; }
        inp.push_back(p);
    }
    for (int i = 0; i < (int)inp.size(); i++) gens[0].push_back(inp[i]);
    extendOrbit(0);
    workq.push_back(0);
    while (!workq.empty()) {
        int i = workq.front();
        workq.pop_front();
        processLevel(i);
    }
    // 大整数（10^9 进制）
    vector<unsigned int> big(1, 1);
    for (int i = 0; i < n; i++) {
        unsigned long long mul = (unsigned long long)orbList[i].size();
        if (mul == 1) continue;
        unsigned long long carry = 0;
        for (size_t j = 0; j < big.size(); j++) {
            unsigned long long cur = (unsigned long long)big[j] * mul + carry;
            big[j] = (unsigned int)(cur % 1000000000ULL);
            carry = cur / 1000000000ULL;
        }
        while (carry) { big.push_back((unsigned int)(carry % 1000000000ULL)); carry /= 1000000000ULL; }
    }
    printf("%u", big.back());
    for (int i = (int)big.size() - 2; i >= 0; i--) printf("%09u", big[i]);
    printf("\n");
    return 0;
}
