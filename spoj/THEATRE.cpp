#include <bits/stdc++.h>
using namespace std;

// THEATRE - Movie Theatre Madness
// Monotonic stack from right to left

const int MOD = 1000000007;

int main() {
    int N;
    scanf("%d", &N);
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d", &a[i]);
    }
    stack<int> st; // stores indices
    long long ans = 1;
    for (int i = N - 1; i >= 0; --i) {
        while (!st.empty() && a[st.top()] <= a[i]) {
            st.pop();
        }
        int val = 1;
        if (!st.empty()) {
            val = a[st.top()];
        }
        ans = ans * val % MOD;
        st.push(i);
    }
    printf("%lld\n", ans);
    return 0;
}
