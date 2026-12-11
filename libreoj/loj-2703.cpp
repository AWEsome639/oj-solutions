#include <cstdio>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    for (int i = 0; i < n; ++i) scanf("%lld", &b[i]);

    priority_queue<pair<long long, int> > chosen;
    long long stock = 0;
    for (int d = 0; d < n; ++d) {
        stock += a[d];
        if (stock >= b[d]) {
            stock -= b[d];
            chosen.push(make_pair(b[d], d));
        } else if (!chosen.empty() && chosen.top().first > b[d]) {
            pair<long long, int> worst = chosen.top();
            chosen.pop();
            stock += worst.first - b[d];
            chosen.push(make_pair(b[d], d));
        }
    }
    vector<int> who;
    while (!chosen.empty()) { who.push_back(chosen.top().second + 1); chosen.pop(); }
    sort(who.begin(), who.end());
    printf("%d\n", (int)who.size());
    for (size_t i = 0; i < who.size(); ++i) printf("%d%c", who[i], i + 1 == who.size() ? '\n' : ' ');
    if (who.empty()) printf("\n");
    return 0;
}
