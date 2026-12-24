#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    string out;
    while (true) {
        int N;
        ll B;
        if (scanf("%d %lld", &N, &B) != 2) break;
        if (N == -1 && B == -1) break;
        vector<ll> a(N);
        ll mx = 0;
        for (int i = 0; i < N; ++i) { scanf("%lld", &a[i]); if (a[i] > mx) mx = a[i]; }
        ll lo = 1, hi = mx;
        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            ll need = 0;
            for (int i = 0; i < N; ++i) {
                need += (a[i] + mid - 1) / mid;
                if (need > B) break;
            }
            if (need <= B) hi = mid;
            else lo = mid + 1;
        }
        out += to_string(lo);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
