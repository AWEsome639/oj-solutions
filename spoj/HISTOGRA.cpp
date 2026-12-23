#include <bits/stdc++.h>
using namespace std;

int main() {
    // Fast input and output
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    while (true) {
        int n;
        if (!(cin >> n)) break;   // end of file
        if (n == 0) break;        // terminator for the last test case

        vector<long long> h(n);
        for (int i = 0; i < n; i++) cin >> h[i];

        // Stack of indices whose heights are strictly increasing
        vector<int> st;
        st.reserve(n);
        long long best = 0;

        for (int i = 0; i < n; i++) {
            // Current height h[i] is the right boundary for popped bars
            while (!st.empty() && h[st.back()] >= h[i]) {
                long long height = h[st.back()];
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                long long width = (long long)i - left - 1;
                best = max(best, height * width);
            }
            st.push_back(i);
        }

        // Remaining bars extend to the right end of the histogram
        while (!st.empty()) {
            long long height = h[st.back()];
            st.pop_back();
            int left = st.empty() ? -1 : st.back();
            long long width = (long long)n - left - 1;
            best = max(best, height * width);
        }

        cout << best << "\n";
    }

    return 0;
}
