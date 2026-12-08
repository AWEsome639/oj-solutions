#include <cstdio>
#include <vector>
using namespace std;

int bit[32005];
int N;
void add(int i) { for (; i <= 32001; i += i & -i) ++bit[i]; }
int sum(int i) { int r = 0; for (; i > 0; i -= i & -i) r += bit[i]; return r; }

int main() {
    if (scanf("%d", &N) != 1) return 0;
    vector<int> ans(N, 0);
    for (int i = 0; i < N; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        int lev = sum(x + 1);
        if (lev < N) ++ans[lev];
        add(x + 1);
    }
    for (int i = 0; i < N; ++i) printf("%d\n", ans[i]);
    return 0;
}
