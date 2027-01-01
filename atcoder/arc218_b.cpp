#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<long long> a(N);
        for (int i = 0; i < N; i++) scanf("%lld", &a[i]);
        sort(a.begin(), a.end());
        vector<long long> val;
        vector<int> cnt;
        for (int i = 0; i < N; i++) {
            if (!val.empty() && val.back() == a[i]) cnt.back()++;
            else { val.push_back(a[i]); cnt.push_back(1); }
        }
        int r = (int)val.size();
        vector<int> Z(r, 0);      // 1 = winning
        Z[r - 1] = 1;
        for (int i = r - 2; i >= 0; i--) {
            long long d = val[i + 1] - val[i];
            bool tailLose = (d == 1 && Z[i + 1]);
            if (tailLose) Z[i] = 1;
            else Z[i] = (cnt[i] >= 2) ? 1 : 0;
        }
        bool alice;
        if (val[0] >= 2) alice = true;
        else if (val[0] == 1) alice = !Z[0];
        else alice = Z[0];
        printf("%s\n", alice ? "Alice" : "Bob");
    }
    return 0;
}
