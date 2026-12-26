#include <bits/stdc++.h>
using namespace std;

int N;
string R, C;
vector<string> patterns[5];
vector<string> answer;
int colMask[5];
int colHas[5];

bool dfs(int row) {
    if (row == N) return true;
    for (const string& p : patterns[row]) {
        int addMask[5] = {0, 0, 0, 0, 0};
        bool ok = true;
        for (int j = 0; j < N; ++j) {
            if (p[j] == '.') continue;
            int bit = 1 << (p[j] - 'A');
            if (colMask[j] & bit) {
                ok = false;
                break;
            }
            if (colHas[j] == 0 && p[j] != C[j]) {
                ok = false;
                break;
            }
            addMask[j] = bit;
        }
        if (!ok) continue;
        int oldHas[5];
        for (int j = 0; j < N; ++j) {
            oldHas[j] = colHas[j];
            if (addMask[j]) {
                colMask[j] |= addMask[j];
                ++colHas[j];
            }
        }
        answer.push_back(p);
        if (dfs(row + 1)) return true;
        answer.pop_back();
        for (int j = 0; j < N; ++j) {
            if (addMask[j]) colMask[j] ^= addMask[j];
            colHas[j] = oldHas[j];
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> R >> C)) return 0;
    for (int i = 0; i < N; ++i) {
        for (int a = 0; a < N; ++a)
            for (int b = 0; b < N; ++b) {
                if (b == a) continue;
                for (int c = 0; c < N; ++c) {
                    if (c == a || c == b) continue;
                    string p(N, '.');
                    p[a] = 'A';
                    p[b] = 'B';
                    p[c] = 'C';
                    char first = 0;
                    for (int j = 0; j < N; ++j)
                        if (p[j] != '.') {
                            first = p[j];
                            break;
                        }
                    if (first == R[i]) patterns[i].push_back(p);
                }
            }
    }
    if (dfs(0)) {
        cout << "Yes\n";
        for (int i = 0; i < N; ++i) cout << answer[i] << '\n';
    } else {
        cout << "No\n";
    }
    return 0;
}
