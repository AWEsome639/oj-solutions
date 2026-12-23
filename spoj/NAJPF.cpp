#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (cin >> T) {}
    else return 0;
    string out;
    for (int tc = 0; tc < T; ++tc) {
        string A, B;
        cin >> A >> B;
        int n = (int)A.size(), m = (int)B.size();
        vector<int> pi(m, 0);
        for (int i = 1; i < m; ++i) {
            int j = pi[i - 1];
            while (j > 0 && B[i] != B[j]) j = pi[j - 1];
            if (B[i] == B[j]) ++j;
            pi[i] = j;
        }
        vector<int> pos;
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j > 0 && A[i] != B[j]) j = pi[j - 1];
            if (A[i] == B[j]) ++j;
            if (j == m) {
                pos.push_back(i - m + 2); // 1-based start
                j = pi[j - 1];
            }
            if (m == 0) break;
        }
        if (pos.empty()) {
            out += "Not Found\n\n";
        } else {
            out += to_string(pos.size());
            out.push_back('\n');
            for (size_t i = 0; i < pos.size(); ++i) {
                if (i) out.push_back(' ');
                out += to_string(pos[i]);
            }
            out += "\n\n";
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
