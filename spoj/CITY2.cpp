#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, caseNo = 0;
    while (scanf("%d", &n) == 1) {
        caseNo++;
        vector<long long> st;
        st.reserve(n);
        int ans = 0;
        for (int i = 0; i < n; i++) {
            long long h;
            scanf("%lld", &h);
            if (h == 0) {
                st.clear();
                continue;
            }
            while (!st.empty() && st.back() > h) st.pop_back();
            if (st.empty() || st.back() != h) {
                st.push_back(h);
                ans++;
            }
        }
        printf("Case %d: %d\n", caseNo, ans);
    }
    return 0;
}
