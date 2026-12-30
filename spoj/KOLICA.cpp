#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
struct Ev { long long T; int a, b; bool operator<(const Ev& o) const { return T < o.T; } };
int X[505], Y[505], D[505]; // D: 0=gore(+y) 1=dolje(-y) 2=lijevo(-x) 3=desno(+x)
int main() {
    int n; if (scanf("%d", &n) != 1) return 0;
    char s[32];
    for (int i = 0; i < n; i++) {
        scanf("%d %d %31s", &X[i], &Y[i], s);
        if (!strcmp(s, "gore")) D[i] = 0;
        else if (!strcmp(s, "dolje")) D[i] = 1;
        else if (!strcmp(s, "lijevo")) D[i] = 2;
        else D[i] = 3;
    }
    vector<Ev> ev;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        int ax = (D[i] >= 2), ay = (D[j] >= 2);
        long long T = -1;
        if (!ax && !ay) { // both along y
            if (X[i] != X[j]) continue;
            int vi = (D[i] == 0) ? 1 : -1, vj = (D[j] == 0) ? 1 : -1;
            if (vi == vj) continue;
            T = (vi == 1) ? (long long)(Y[j] - Y[i]) : (long long)(Y[i] - Y[j]);
        } else if (ax && ay) { // both along x
            if (Y[i] != Y[j]) continue;
            int vi = (D[i] == 3) ? 1 : -1, vj = (D[j] == 3) ? 1 : -1;
            if (vi == vj) continue;
            T = (vi == 1) ? (long long)(X[j] - X[i]) : (long long)(X[i] - X[j]);
        } else {
            int pi = ax ? i : j;   // along x
            int pj = ax ? j : i;   // along y
            int vx = (D[pi] == 3) ? 1 : -1, vy = (D[pj] == 0) ? 1 : -1;
            long long T1 = 2LL * (long long)(X[pj] - X[pi]) * vx;
            long long T2 = 2LL * (long long)(Y[pi] - Y[pj]) * vy;
            if (T1 != T2) continue;
            T = T1;
        }
        if (T <= 0) continue;
        ev.push_back({T, i, j});
    }
    sort(ev.begin(), ev.end());
    vector<char> alive(n, 1);
    size_t p = 0;
    while (p < ev.size()) {
        size_t q = p;
        while (q < ev.size() && ev[q].T == ev[p].T) q++;
        vector<int> kill;
        for (size_t k = p; k < q; k++) {
            int a = ev[k].a, b = ev[k].b;
            if (alive[a] && alive[b]) { kill.push_back(a); kill.push_back(b); }
        }
        for (int id : kill) alive[id] = 0;
        p = q;
    }
    bool any = false;
    for (int i = 0; i < n; i++) if (alive[i]) { printf("%d\n", i + 1); any = true; }
    if (!any) printf("nema\n");
    return 0;
}
