#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD1 = 1000000007LL, MOD2 = 1000000009LL, BASE = 911382323LL;
struct Hashes { vector<int> h1, h2; };
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<string> s(N);
    int maxLen = 0;
    for (int i = 0; i < N; ++i) {
        cin >> s[i];
        if ((int)s[i].size() > maxLen) maxLen = (int)s[i].size();
    }
    vector<ll> pw1(maxLen + 1, 1), pw2(maxLen + 1, 1);
    for (int i = 1; i <= maxLen; ++i) {
        pw1[i] = pw1[i-1] * BASE % MOD1;
        pw2[i] = pw2[i-1] * BASE % MOD2;
    }
    vector<Hashes> H(N);
    for (int i = 0; i < N; ++i) {
        int L = s[i].size();
        H[i].h1.assign(L + 1, 0);
        H[i].h2.assign(L + 1, 0);
        for (int j = 0; j < L; ++j) {
            int c = s[i][j] - 'a' + 1;
            H[i].h1[j+1] = (int)(((ll)H[i].h1[j] * BASE + c) % MOD1);
            H[i].h2[j+1] = (int)(((ll)H[i].h2[j] * BASE + c) % MOD2);
        }
    }
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    string out;
    out.reserve(Q * 4);
    for (int qi = 0; qi < Q; ++qi) {
        int a, b;
        scanf("%d %d", &a, &b);
        int hi = min((int)s[a].size(), (int)s[b].size());
        int lo = 0;
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (H[a].h1[mid] == H[b].h1[mid] && H[a].h2[mid] == H[b].h2[mid]) lo = mid;
            else hi = mid - 1;
        }
        out += to_string(lo); out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
