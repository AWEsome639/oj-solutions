#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<long long> inner(N), outer(N);
        for (int i = 0; i < N; i++) {
            scanf("%lld %lld", &inner[i], &outer[i]);
        }
        long long max1 = -1, max2 = -1;
        int cntMax = 0;
        for (int i = 0; i < N; i++) {
            long long R = outer[i];
            if (R > max1) { max2 = max1; max1 = R; cntMax = 1; }
            else if (R == max1) cntMax++;
            else if (R > max2) max2 = R;
        }
        int ans = -1;
        for (int i = 0; i < N; i++) {
            long long maxExcl;
            if (outer[i] == max1 && cntMax == 1) maxExcl = max2;
            else maxExcl = max1;
            if (maxExcl < inner[i]) { ans = i + 1; break; }
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
