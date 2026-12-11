#include <cstdio>
#include <cstring>
#include <deque>
using namespace std;

int n;
char src[1000006], dst[1000006];
int bit[1000006];

static inline void poke(int i) { for (; i <= n; i += i & (-i)) ++bit[i]; }
static inline int ask(int i) { int s = 0; for (; i > 0; i -= i & (-i)) s += bit[i]; return s; }

int main() {
    if (scanf("%d", &n) != 1) return 0;
    scanf("%s", src);
    scanf("%s", dst);
    deque<int> pos[26];
    for (int i = 0; i < n; ++i) pos[src[i] - 'A'].push_back(i + 1);
    long long swaps = 0;
    for (int i = 0; i < n; ++i) {
        int c = dst[i] - 'A';
        int p = pos[c].front();
        pos[c].pop_front();
        swaps += i - ask(p);
        poke(p);
    }
    printf("%lld\n", swaps);
    return 0;
}
