#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        static char sbuf[1000005], pbuf[1000005];
        scanf("%s %s", sbuf, pbuf);
        int n = (int)strlen(sbuf), m = (int)strlen(pbuf);
        vector<int> pi(m, 0);
        for (int i = 1; i < m; ++i) {
            int j = pi[i - 1];
            while (j > 0 && pbuf[i] != pbuf[j]) j = pi[j - 1];
            if (pbuf[i] == pbuf[j]) ++j;
            pi[i] = j;
        }
        vector<int> occ;
        occ.reserve(n / max(1, m) + 2);
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j > 0 && sbuf[i] != pbuf[j]) j = pi[j - 1];
            if (sbuf[i] == pbuf[j]) ++j;
            if (j == m) {
                occ.push_back(i - m + 1);
                j = pi[j - 1];
            }
        }
        int M = (int)occ.size();
        vector<int> nxt(M + 1, M);
        {
            int r = 0;
            for (int k = 0; k < M; ++k) {
                long long target = (long long)occ[k] + m;
                if (r < k + 1) r = k + 1;
                while (r < M && occ[r] < target) ++r;
                nxt[k] = r;
            }
        }
        int LOG = 1;
        while ((1 << LOG) <= M) ++LOG;
        vector<vector<int>> up(LOG, vector<int>(M + 1, M));
        for (int k = 0; k < M; ++k) up[0][k] = nxt[k];
        up[0][M] = M;
        for (int p = 1; p < LOG; ++p) {
            for (int k = 0; k <= M; ++k) {
                up[p][k] = up[p - 1][up[p - 1][k]];
            }
        }
        out += "Case " + to_string(tc) + ":\n";
        int q;
        scanf("%d", &q);
        while (q--) {
            int qi, qj;
            scanf("%d %d", &qi, &qj);
            long long limit = (long long)qj - m + 1;
            if (limit < qi || M == 0) { out += "0\n"; continue; }
            int k = (int)(lower_bound(occ.begin(), occ.end(), qi) - occ.begin());
            if (k >= M || occ[k] > limit) { out += "0\n"; continue; }
            int cur = k;
            long long cnt = 1;
            for (int p = LOG - 1; p >= 0; --p) {
                int nx = up[p][cur];
                if (nx < M && occ[nx] <= limit) {
                    cur = nx;
                    cnt += (1LL << p);
                }
            }
            out += to_string(cnt);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
