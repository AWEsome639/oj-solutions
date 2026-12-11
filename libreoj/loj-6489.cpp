#include <cstdio>
#include <queue>
#include <vector>
#include <cstdlib>
using namespace std;

typedef long long ll;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<ll> block;
    ll acc = 0;
    int sign = 0;
    for (int i = 0; i < n; ++i) {
        ll x;
        scanf("%lld", &x);
        if (x == 0) continue;
        int s = x > 0 ? 1 : -1;
        if (sign == 0) { sign = s; acc = x; }
        else if (s == sign) acc += x;
        else { block.push_back(acc); sign = s; acc = x; }
    }
    if (sign != 0) block.push_back(acc);

    size_t head = 0, tail = block.size();
    while (head < tail && block[head] < 0) ++head;
    while (tail > head && block[tail - 1] < 0) --tail;

    vector<ll> v(block.begin() + head, block.begin() + tail);
    int cnt = (int)v.size();
    if (m <= 0 || cnt == 0) { printf("0\n"); return 0; }

    long long total = 0;
    int positive = 0;
    for (int i = 0; i < cnt; ++i) if (v[i] > 0) { total += v[i]; ++positive; }
    if (positive <= m) { printf("%lld\n", total); return 0; }

    int N = cnt;
    vector<int> pre(N), nex(N);
    vector<char> live(N, 1);
    for (int i = 0; i < N; ++i) { pre[i] = i - 1; nex[i] = i + 1; }

    typedef pair<long long, int> item;
    priority_queue<item, vector<item>, greater<item> > heap;
    for (int i = 0; i < N; ++i) heap.push(item(llabs(v[i]), i));

    long long answer = total;
    int cur = positive;
    while (cur > m) {
        item top = heap.top();
        heap.pop();
        int x = top.second;
        if (!live[x] || llabs(v[x]) != top.first) continue;
        int l = pre[x], r = nex[x];
        if (l >= 0 && r < N) {
            answer -= llabs(v[x]);
            --cur;
            v[x] = v[l] + v[x] + v[r];
            live[l] = live[r] = 0;
            int L = pre[l], R = nex[r];
            pre[x] = L; if (L >= 0) nex[L] = x;
            nex[x] = R; if (R < N) pre[R] = x;
            heap.push(item(llabs(v[x]), x));
        } else {
            live[x] = 0;
            if (v[x] > 0) { answer -= v[x]; --cur; }
            if (l >= 0) nex[l] = r;
            if (r < N) pre[r] = l;
        }
    }
    printf("%lld\n", answer);
    return 0;
}
