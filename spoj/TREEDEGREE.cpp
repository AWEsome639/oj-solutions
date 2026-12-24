#include <bits/stdc++.h>
using namespace std;
static inline int readInt() {
    int x = 0, c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}
int main() {
    int T = readInt();
    string out;
    vector<int> st;
    while (T--) {
        int N = readInt();
        vector<int> degree(N + 1, 0);
        st.clear();
        st.reserve(N);
        for (int i = 0; i < 2 * N; ++i) {
            int v = readInt();
            if (!st.empty() && st.back() == v) {
                st.pop_back();
            } else {
                if (!st.empty()) {
                    degree[st.back()]++;
                    degree[v]++;
                }
                st.push_back(v);
            }
        }
        int mx = 0;
        for (int i = 1; i <= N; ++i) if (degree[i] > mx) mx = degree[i];
        out += to_string(mx);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
