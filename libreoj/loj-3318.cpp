#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
int n;
vector<int> buck[200005];
int q[200005];
int bit[200005];
void update(int i) { for (; i <= n; i += i & (-i)) bit[i]++; }
int ask(int i) { int s = 0; for (; i > 0; i -= i & (-i)) s += bit[i]; return s; }
int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        int d;
        scanf("%d", &d);
        if (d > n) d = n;
        buck[d].push_back(i);
    }
    priority_queue<int> pq;
    for (int i = n; i >= 1; i--) {
        for (size_t j = 0; j < buck[i].size(); j++) pq.push(buck[i][j]);
        if (pq.empty()) { puts("-1"); return 0; }
        q[i] = pq.top();
        pq.pop();
    }
    long long ans = 0;
    for (int i = n; i >= 1; i--) {
        ans += ask(q[i] - 1);
        update(q[i]);
    }
    printf("%lld\n", ans);
    return 0;
}
