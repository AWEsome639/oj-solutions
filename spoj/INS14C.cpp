#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    string out;
    while (T--) {
        int N, K;
        string s;
        cin >> N >> K >> s;
        vector<int> zeros, ones;
        zeros.reserve(N); ones.reserve(N);
        for (int i = 0; i < N; ++i) {
            if (s[i] == '0') zeros.push_back(i);
            else ones.push_back(i);
        }
        vector<char> removed(N, 0);
        size_t zp = 0, op = 0;
        int moves = N - K;
        for (int step = 0; step < moves; ++step) {
            if ((step & 1) == 0) { // Sharry minimize: remove leftmost active '1', else leftmost '0'
                int pos;
                if (op < ones.size()) pos = ones[op++];
                else pos = zeros[zp++];
                removed[pos] = 1;
            } else { // Digo maximize: remove leftmost active '0', else leftmost '1'
                int pos;
                if (zp < zeros.size()) pos = zeros[zp++];
                else pos = ones[op++];
                removed[pos] = 1;
            }
        }
        for (int i = 0; i < N; ++i) if (!removed[i]) out.push_back(s[i]);
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
