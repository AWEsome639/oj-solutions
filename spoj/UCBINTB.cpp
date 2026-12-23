#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<string> words(N);
    for (int i = 0; i < N; ++i) {
        char buf[128];
        scanf("%s", buf);
        words[i] = buf;
    }
    static int ans[26 * 26 * 26];
    fill(ans, ans + 26 * 26 * 26, -1);
    int remaining = 26 * 26 * 26;
    for (int wi = 0; wi < N && remaining > 0; ++wi) {
        const string &w = words[wi];
        int L = (int)w.size();
        int nxt[105][26];
        for (int c = 0; c < 26; ++c) nxt[L][c] = -1;
        for (int pos = L - 1; pos >= 0; --pos) {
            for (int c = 0; c < 26; ++c) nxt[pos][c] = nxt[pos + 1][c];
            nxt[pos][w[pos] - 'a'] = pos;
        }
        for (int x = 0; x < 26; ++x) {
            int px = nxt[0][x];
            if (px < 0) continue;
            for (int y = 0; y < 26; ++y) {
                int py = (px + 1 <= L) ? nxt[px + 1][y] : -1;
                if (py < 0) continue;
                for (int z = 0; z < 26; ++z) {
                    int pz = (py + 1 <= L) ? nxt[py + 1][z] : -1;
                    if (pz < 0) continue;
                    int code = (x * 26 + y) * 26 + z;
                    if (ans[code] == -1) {
                        ans[code] = wi;
                        --remaining;
                    }
                }
            }
        }
    }
    string out;
    for (int i = 0; i < M; ++i) {
        char buf[8];
        scanf("%s", buf);
        int code = ((buf[0] - 'A') * 26 + (buf[1] - 'A')) * 26 + (buf[2] - 'A');
        if (ans[code] >= 0) out += words[ans[code]];
        else out += "No valid word";
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
