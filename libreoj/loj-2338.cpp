#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;

static const int MAXN = 1005;
static vector<int> opt[MAXN];
static int mate[MAXN];
static char seen[MAXN];
static int tnum;   /* total number of tricks */

static bool augment(int u) {
    for (int k = 0; k < (int)opt[u].size(); ++k) {
        int v = opt[u][k];
        if (seen[v]) continue;
        seen[v] = 1;
        if (mate[v] == -1 || augment(mate[v])) {
            mate[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    tnum = n;
    for (int i = 1; i <= m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        opt[i].push_back(a);
        if (b != a) opt[i].push_back(b);
    }
    memset(mate, -1, sizeof(mate));
    int passed = 0;
    for (int i = 1; i <= m; ++i) {
        memset(seen, 0, sizeof(char) * (tnum + 1));
        if (augment(i)) passed = i;
        else break;
    }
    printf("%d\n", passed);
    return 0;
}
