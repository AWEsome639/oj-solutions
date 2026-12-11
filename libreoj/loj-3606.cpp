#include <algorithm>
#include <cstdio>

const int MAXN = 500005;
const long long NEG = -1000000000000000000LL;

struct Fish {
    long long w;
    int id;
    bool operator<(const Fish &o) const { return w < o.w; }
};

Fish f[MAXN];
long long pref[MAXN];
long long tailMax[MAXN];
char res[MAXN];

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        scanf("%lld", &f[i].w);
        f[i].id = i;
    }
    std::sort(f, f + n);
    pref[0] = 0;
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + f[i].w;
    tailMax[n - 1] = NEG;
    for (int i = n - 2; i >= 0; --i) {
        long long d = f[i + 1].w - pref[i + 1];
        tailMax[i] = std::max(tailMax[i + 1], d);
    }
    for (int i = 0; i < n; ++i) {
        bool ok = (tailMax[i] < 0);
        if (ok && i > 0 && f[0].w == f[i].w) ok = false;
        res[f[i].id] = ok ? 'T' : 'N';
    }
    res[n] = 0;
    puts(res);
    return 0;
}
