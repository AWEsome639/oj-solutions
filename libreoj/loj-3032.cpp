#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
static ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    int N, L;
    if (scanf("%d %d", &N, &L) != 2) return 0;
    vector<vector<ll>> V(N, vector<ll>(L));
    vector<ll> S(N, 0);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < L; j++) { scanf("%lld", &V[i][j]); S[i] += V[i][j]; }
    }
    if (N == 1) { puts("1"); return 0; }
    vector<int> cur(N, 0);
    vector<ll> pref(N, 0);
    vector<char> taken(N, 0);
    vector<int> perm;
    vector<pair<ll,ll>> outCuts;
    for (int k = 1; k <= N - 1; k++) {
        int best = -1;
        ll bestA = 0, bestB = 1;
        for (int i = 0; i < N; i++) {
            if (taken[i]) continue;
            ll target = (ll)k * S[i];
            while (cur[i] < L && (i128)(pref[i] + V[i][cur[i]]) * N < (i128)target) {
                pref[i] += V[i][cur[i]];
                cur[i]++;
            }
            ll B = V[i][cur[i]] * (ll)N;
            ll A = (ll)cur[i] * B + (target - pref[i] * (ll)N);
            ll g = gcdll(A, B);
            ll ra = A / g, rb = B / g;
            if (best == -1 || (i128)ra * bestB < (i128)bestA * rb) {
                best = i; bestA = ra; bestB = rb;
            }
        }
        taken[best] = 1;
        perm.push_back(best + 1);
        outCuts.push_back(make_pair(bestA, bestB));
    }
    for (int i = 0; i < N; i++) if (!taken[i]) perm.push_back(i + 1);
    string out;
    for (auto &p : outCuts) {
        out += to_string(p.first); out += ' '; out += to_string(p.second); out += '\n';
    }
    for (int i = 0; i < N; i++) {
        if (i) out += ' ';
        out += to_string(perm[i]);
    }
    out += '\n';
    fputs(out.c_str(), stdout);
    return 0;
}
