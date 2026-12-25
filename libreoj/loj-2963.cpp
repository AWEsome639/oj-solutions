#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int N, X;
    if (scanf("%d %d", &N, &X) != 2) return 0;
    vector<int> h(N);
    ll sumH = 0;
    for (int i = 0; i < N; i++) { scanf("%d", &h[i]); sumH += h[i]; }
    if (X > N) { printf("%lld\n0\n", sumH); return 0; }
    int K = N - X + 1;
    vector<int> m(K);
    vector<int> dq(max(N, K) + 1);
    int head = 0, tail = 0;
    for (int i = 0; i < N; i++) {
        while (head < tail && h[dq[tail - 1]] >= h[i]) tail--;
        dq[tail++] = i;
        if (dq[head] <= i - X) head++;
        if (i >= X - 1) m[i - X + 1] = h[dq[head]];
    }
    vector<int> p(N), pos(N);
    head = tail = 0;
    for (int i = 0; i < N; i++) {
        if (i < K) {
            while (head < tail && m[dq[tail - 1]] <= m[i]) tail--;
            dq[tail++] = i;
        }
        int low = i - X + 1;
        while (head < tail && dq[head] < low) head++;
        p[i] = m[dq[head]];
        pos[i] = dq[head];
    }
    ll painted = 0, strokes = 0;
    int lsel = -1, vsel = -1;
    for (int i = 0; i < N; i++) {
        painted += p[i];
        if (lsel >= 0 && i <= lsel + X - 1 && p[i] == vsel) continue;
        lsel = pos[i];
        vsel = p[i];
        strokes++;
    }
    printf("%lld\n%lld\n", sumH - painted, strokes);
    return 0;
}
