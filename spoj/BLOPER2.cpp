#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N;
ll S;
ll a[25];
int m, h;
const int mult[4] = {1, -1, 2, -2};
const char opch[4] = {'+', '-', '.', '~'};
vector<pair<ll, unsigned int>> leftStates;
void genLeft(int idx, ll sum, unsigned int code) {
    if (idx == h) { leftStates.push_back({sum, code}); return; }
    for (int d = 0; d < 4; ++d)
        genLeft(idx + 1, sum + (ll)mult[d] * a[1 + idx], (code << 2) | (unsigned)d);
}
bool genRight(int idx, ll sum, unsigned int code) {
    if (idx == m - h) {
        ll need = S - sum;
        auto it = lower_bound(leftStates.begin(), leftStates.end(), make_pair(need, 0u));
        if (it != leftStates.end() && it->first == need) {
            string ops(m, ' ');
            unsigned int lc = it->second;
            for (int i = h - 1; i >= 0; --i) { ops[i] = opch[lc & 3u]; lc >>= 2; }
            for (int i = m - 1; i >= h; --i) { ops[i] = opch[code & 3u]; code >>= 2; }
            puts(ops.c_str());
            return true;
        }
        return false;
    }
    for (int d = 0; d < 4; ++d) {
        if (genRight(idx + 1, sum + (ll)mult[d] * a[1 + h + idx], (code << 2) | (unsigned)d)) return true;
    }
    return false;
}
int main() {
    if (scanf("%d %lld", &N, &S) != 2) return 0;
    for (int i = 0; i < N; ++i) scanf("%lld", &a[i]);
    m = N - 1;
    h = m / 2;
    leftStates.reserve(1u << (2 * h));
    genLeft(0, 0, 0);
    sort(leftStates.begin(), leftStates.end());
    S -= a[0];
    if (!genRight(0, 0, 0)) puts("Impossible");
    return 0;
}
