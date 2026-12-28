#include <bits/stdc++.h>
using namespace std;
struct Run { int l, r; int ch; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> c(26, 0);
    for (int i = 0; i < K; i++) {
        char ch; long long cnt;
        cin >> ch >> cnt;
        c[ch - 'A'] = cnt;
    }
    int P; cin >> P;
    vector<int> req(P);
    for (int i = 0; i < P; i++) { cin >> req[i]; req[i]--; }
    long long odd = 0;
    for (int i = 0; i < 26; i++) if (c[i] & 1) odd++;
    if (odd > N) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vector<int> diag(N, -1);
    vector<vector<Run>> runs(N);
    long long D = N;
    for (int i = 0; i < N; i++) {
        int chosen = -1;
        for (int l = 0; l < 26; l++) {
            if (c[l] == 0) continue;
            long long newOdd = odd + ((c[l] % 2 == 0) ? 1 : -1);
            long long newD = D - 1;
            if (newOdd <= newD) {
                chosen = l;
                c[l]--;
                odd = newOdd;
                D = newD;
                break;
            }
        }
        diag[i] = chosen;
        long long len = N - 1 - i;
        int nextCol = i + 1;
        while (len > 0) {
            int l = 0;
            while (l < 26 && c[l] < 2) l++;
            if (l == 26) break; // should not happen
            long long take = min<long long>(len, c[l] / 2);
            runs[i].push_back({nextCol, (int)(nextCol + take - 1), l});
            nextCol += (int)take;
            len -= take;
            c[l] -= 2 * take;
        }
    }
    auto getRun = [&](int row, int col) -> int {
        for (const auto &ru : runs[row]) {
            if (ru.l <= col && col <= ru.r) return ru.ch;
        }
        return 0;
    };
    string out;
    out.reserve((size_t)N * (P + 1));
    for (int r = 0; r < N; r++) {
        for (int idx = 0; idx < P; idx++) {
            int col = req[idx];
            int ch;
            if (col == r) ch = diag[r];
            else if (col < r) ch = getRun(col, r);
            else ch = getRun(r, col);
            out.push_back((char)('A' + ch));
        }
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
