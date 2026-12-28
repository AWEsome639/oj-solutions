#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    string dummy;
    getline(cin, dummy);
    while (N--) {
        int A, K;
        cin >> A >> K;
        getline(cin, dummy);
        vector<string> words(K);
        for (int i = 0; i < K; ++i) {
            getline(cin, words[i]);
        }
        for (int i = 0; i < K; ++i) if (!words[i].empty() && words[i].back() == '\r') words[i].pop_back();
        string msg;
        getline(cin, msg);
        if (!msg.empty() && msg.back() == '\r') msg.pop_back();

        vector<vector<bool>> reach(A, vector<bool>(A, false));
        bool inconsistent = false;

        for (int i = 0; i + 1 < K; ++i) {
            const string &a = words[i];
            const string &b = words[i + 1];
            int p = 0;
            while (p < (int)a.size() && p < (int)b.size() && a[p] == b[p]) ++p;
            if (p == (int)a.size() || p == (int)b.size()) {
                if (a.size() > b.size()) {
                    inconsistent = true;
                    break;
                }
            } else {
                int u = a[p] - 'a';
                int v = b[p] - 'a';
                reach[u][v] = true;
            }
        }

        if (!inconsistent) {
            for (int k = 0; k < A; ++k) {
                for (int i = 0; i < A; ++i) {
                    for (int j = 0; j < A; ++j) {
                        if (reach[i][k] && reach[k][j]) reach[i][j] = true;
                    }
                }
            }
            for (int i = 0; i < A; ++i) {
                if (reach[i][i]) {
                    inconsistent = true;
                    break;
                }
            }
        }

        if (inconsistent) {
            cout << "Message cannot be decrypted.\n";
            continue;
        }

        vector<bool> used(A, false);
        for (char c : msg) {
            if (c >= 'a' && c < 'a' + A) used[c - 'a'] = true;
        }

        bool unique = true;
        for (int i = 0; i < A; ++i) {
            if (!used[i]) continue;
            for (int j = 0; j < A; ++j) {
                if (i == j) continue;
                if (!reach[i][j] && !reach[j][i]) {
                    unique = false;
                    break;
                }
            }
            if (!unique) break;
        }

        if (!unique) {
            cout << "Message cannot be decrypted.\n";
            continue;
        }

        string ans;
        for (char c : msg) {
            if (c >= 'a' && c < 'a' + A) {
                int idx = c - 'a';
                int rank = 0;
                for (int j = 0; j < A; ++j) {
                    if (reach[j][idx]) ++rank;
                }
                ans.push_back('a' + rank);
            } else {
                ans.push_back(c);
            }
        }
        cout << ans << "\n";
    }
    return 0;
}
