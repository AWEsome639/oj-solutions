// UOJ #697 【候选队互测2022】广为人知题
// naive baseline: per-pattern occurrence lists (KMP over S) + binary search per query
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m, q;
string S;
vector<int> tl, tr;
vector<vector<int>> occ; // occurrence start positions (1-based) of each pattern
vector<int> plen;

int main(){
    if(scanf("%d %d %d", &n, &m, &q) != 3) return 0;
    {
        char *buf = (char*)malloc(n + 2);
        if(scanf("%s", buf) != 1) return 0;
        S = string(buf, buf + n);
        free(buf);
    }
    tl.resize(m); tr.resize(m); plen.resize(m);
    for(int i = 0; i < m; i++){ scanf("%d %d", &tl[i], &tr[i]); plen[i] = tr[i] - tl[i] + 1; }
    // KMP per pattern over S, only if total work is bounded
    occ.resize(m);
    bool feasible = (double)n * m <= 6e8;
    if(feasible){
        vector<int> nxt;
        for(int i = 0; i < m; i++){
            int L = plen[i];
            int st = tl[i] - 1;
            // pattern text = S[st .. st+L-1]
            nxt.assign(L + 1, 0);
            for(int j = 1; j < L; j++){
                int k = nxt[j];
                while(k && S[st+j] != S[st+k]) k = nxt[k];
                nxt[j+1] = (S[st+j] == S[st+k]) ? k + 1 : 0;
            }
            int k = 0;
            for(int p = 0; p < n; p++){
                while(k && S[p] != S[st+k]) k = nxt[k];
                if(S[p] == S[st+k]) k++;
                if(k == L){ occ[i].push_back(p - L + 2); k = nxt[k]; }
            }
        }
    }
    for(int j = 0; j < q; j++){
        int ql, qr; scanf("%d %d", &ql, &qr);
        ll ans = 0;
        if(feasible){
            for(int i = 0; i < m; i++){
                int hi = qr - plen[i] + 1; // max allowed start
                if(hi < ql) continue;
                ans += upper_bound(occ[i].begin(), occ[i].end(), hi) - lower_bound(occ[i].begin(), occ[i].end(), ql);
            }
        } else {
            // fallback: direct scan (small n only)
            if((ll)n * m <= 2e7){
                for(int i = 0; i < m; i++){
                    int L = plen[i]; int st = tl[i] - 1;
                    if(L > qr - ql + 1) continue;
                    for(int p = ql; p + L - 1 <= qr; p++){
                        if(S.compare(p - 1, L, S, st, L) == 0) ans++;
                    }
                }
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
