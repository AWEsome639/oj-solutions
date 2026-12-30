#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static inline ll tri(ll r){ return r*(r+1)/2; }
static inline ll ceildiv2(ll a){ return a >= 0 ? (a+1)/2 : -((-a)/2); }

// max over lines (slope*mq + intercept) at query points; monotone slopes decreasing,
// queries increasing -> simple deque CHT. Returns max value.
struct CHT {
    vector<ll> ms, bs;
    int head = 0;
    void addLine(ll m, ll b){
        // slopes strictly decreasing
        while(ms.size() - head >= 2){
            int k = (int)ms.size();
            // remove last if intersection order bad: (b3-b1)/(m1-m3) <= (b2-b1)/(m1-m2)
            ll m1 = ms[k-2], b1 = bs[k-2], m2 = ms[k-1], b2 = bs[k-1];
            // new line (m,b); bad if (b-b1)*(m1-m2) <= (b2-b1)*(m1-m)
            if((__int128)(b-b1)*(m1-m2) <= (__int128)(b2-b1)*(m1-m)){
                ms.pop_back(); bs.pop_back();
            } else break;
        }
        ms.push_back(m); bs.push_back(b);
    }
    ll query(ll x){
        while(ms.size() - head >= 2 &&
              ms[head]*x + bs[head] <= ms[head+1]*x + bs[head+1]) head++;
        return ms[head]*x + bs[head];
    }
};

// sum of tri(run lengths) when splitting 'total' into 'parts' balanced runs
static inline ll splitCost(ll total, int parts){
    if(total < 0) return (ll)4e18; // infeasible
    ll q = total / parts, r = total % parts;
    return r*tri(q+1) + (parts-r)*tri(q);
}

// maximal circular runs of arcs != blocker; blocker must exist.
// returns vector of (start index, length)
static vector<pair<int,int>> gapsOf(const string& s, char blocker){
    int n = (int)s.size();
    int p = -1;
    for(int i=0;i<n;i++) if(s[i]==blocker){ p=i; break; }
    vector<pair<int,int>> res;
    int i = (p+1)%n, cnt = 0, st = i;
    for(int k=0;k<n;k++){
        int idx = (p+1+k)%n;
        if(s[idx]!=blocker){
            if(cnt==0) st = idx;
            cnt++;
        } else {
            if(cnt>0) res.push_back({st,cnt});
            cnt = 0;
        }
    }
    if(cnt>0) res.push_back({st,cnt});
    (void)i;
    return res;
}

// regime: no arcs of type 'absent' (the other one-way type), 'present' exists.
// M = n(n-1)/2 all-cw (or all-ccw) baseline; flexible pairs correspond to
// intervals inside gaps of the present blocker. gain = F - bestSavings with
// a global budget of 2 "cuts" distributed among gaps.
static ll solveOneType(const string& s, char present){
    int n = (int)s.size();
    ll M = (ll)n*(n-1)/2;
    auto gaps = gapsOf(s, present);
    ll F = 0, totalFree = 0;
    ll bestSav2 = -1, sav1a = -1, sav1b = -1; // top two sav1
    for(auto& g : gaps){
        ll m = g.second;
        F += tri(m);
        totalFree += m;
        ll c0 = tri(m);
        ll sav1 = c0 - splitCost(m-1, 2);
        if(sav1 > sav1a){ sav1b = sav1a; sav1a = sav1; }
        else if(sav1 > sav1b){ sav1b = sav1; }
        if(m >= 2){
            ll sav2 = c0 - splitCost(m-2, 3);
            bestSav2 = max(bestSav2, sav2);
        }
    }
    ll budget = min<ll>(2, totalFree);
    ll best = 0;
    if(budget == 2){
        best = max(bestSav2, sav1a + sav1b);
    } else if(budget == 1){
        best = sav1a;
    }
    if(best < 0) best = 0;
    ll gain = F - best;
    if(gain < 0) gain = 0;
    return M - gain;
}

int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    static char buf[100006];
    while(t--){
        int n; scanf("%d",&n);
        scanf("%s", buf);
        string s(buf);
        bool hasA=false, hasC=false;
        for(char c : s){ if(c=='A') hasA=true; else if(c=='C') hasC=true; }
        ll ans;
        if(!hasA && !hasC){
            ans = (ll)n*n/4;
        } else if(!hasC){
            ans = solveOneType(s, 'A');
        } else if(!hasA){
            ans = solveOneType(s, 'C');
        } else {
            auto agaps = gapsOf(s, 'A');
            auto cgaps = gapsOf(s, 'C');
            // base(e) = CW(e) + CCW(e)
            vector<ll> base(n, 0);
            for(auto& g : agaps){
                int st = g.first, m = g.second;
                for(int tt=1; tt<=m; tt++)
                    base[(st+tt-1)%n] += (ll)tt*(m+1-tt);
            }
            for(auto& g : cgaps){
                int st = g.first, m = g.second;
                for(int tt=1; tt<=m; tt++)
                    base[(st+tt-1)%n] += (ll)tt*(m+1-tt);
            }
            // find A-free gap containing all C's (if any)
            int totalC = 0;
            for(char c : s) if(c=='C') totalC++;
            int gi = -1;
            for(int k=0;k<(int)agaps.size();k++){
                int st = agaps[k].first, m = agaps[k].second;
                int cnt = 0;
                for(int tt=0; tt<m; tt++) if(s[(st+tt)%n]=='C') cnt++;
                if(cnt == totalC){ gi = k; break; }
            }
            if(gi < 0){
                // no flexible pairs: all forced
                ans = *max_element(base.begin(), base.end());
            } else {
                int st = agaps[gi].first, m = agaps[gi].second;
                int f = -1, l = -1;
                for(int tt=1; tt<=m; tt++){
                    if(s[(st+tt-1)%n]=='C'){ if(f<0) f=tt; l=tt; }
                }
                ll K = m-l+1;
                ll F = (ll)f*K;
                const ll NEG = (ll)-4e18;
                ll A1 = NEG, A2p = NEG, B1 = NEG, B2p = NEG;
                vector<char> inG(n, 0);
                vector<ll> bL, bR; // bL[i] i=1..f-1 ; bR[j] j=1..K-1
                for(int tt=1; tt<=m; tt++){
                    int e = (st+tt-1)%n;
                    inG[e] = 1;
                    ll cov;
                    if(tt < f) cov = (ll)tt*K;
                    else if(tt <= l) cov = F;
                    else cov = (ll)f*(m-tt+1);
                    if(tt>=f && tt<=l) A1 = max(A1, base[e]);
                    else {
                        B2p = max(B2p, base[e]-cov);
                        if(tt < f) bL.push_back(base[e]);
                    }
                    A2p = max(A2p, base[e]+cov);
                }
                // bR indexed by j = m-t'+1 (from right end): t' = m-j+1, j=1..K-1
                for(int j=1; j<=K-1; j++){
                    int tt = m - j + 1;
                    bR.push_back(base[(st+tt-1)%n]);
                }
                A2p -= F;
                for(int e=0;e<n;e++) if(!inG[e]) B1 = max(B1, base[e]);
                // prefix-max envelopes (coverage profiles are monotone)
                vector<ll> eL(bL.size()), eR(bR.size());
                {
                    ll cur = NEG;
                    for(int i=0;i<(int)bL.size();i++){ cur = max(cur, bL[i] + (ll)(i+1)*K); eL[i] = cur; }
                    cur = NEG;
                    for(int j=0;j<(int)bR.size();j++){ cur = max(cur, bR[j] + (ll)f*(j+1)); eR[j] = cur; }
                }
                // relaxed corner bound: max_{i,j} ceil((eL[i]+eR[j]-2F-2ij)/2)
                ll cornerRelax = NEG;
                if(!eL.empty() && !eR.empty()){
                    CHT cht;
                    for(int j=(int)eR.size(); j>=1; j--)
                        cht.addLine(-(ll)j, eR[j-1]);
                    ll best = NEG;
                    for(int i=1; i<=(int)eL.size(); i++){
                        ll v = eL[i-1] + cht.query(2LL*i);
                        best = max(best, v);
                    }
                    cornerRelax = ceildiv2(best - 2*F);
                }
                ll L0 = 0;
                L0 = max(L0, A1 - F);
                L0 = max(L0, A2p - F);
                if(B1 != NEG) L0 = max(L0, B1 - F);
                if(B2p != NEG) L0 = max(L0, B2p - F);
                if(B1 != NEG){
                    L0 = max(L0, ceildiv2(A1 + B1 - F));
                    L0 = max(L0, ceildiv2(A2p + B1 - F));
                }
                if(B2p != NEG){
                    L0 = max(L0, ceildiv2(A1 + B2p - F));
                    L0 = max(L0, ceildiv2(A2p + B2p - F));
                }
                if(cornerRelax != NEG) L0 = max(L0, cornerRelax);
                if(L0 < 0) L0 = 0;
                // exact feasibility check for a given L
                auto feasible = [&](ll L)->bool{
                    ll lo = max((ll)0, max(A1 - L, A2p - L));
                    ll hi = F;
                    if(B1 != NEG) hi = min(hi, F + L - B1);
                    if(B2p != NEG) hi = min(hi, F + L - B2p);
                    if(lo > hi) return false;
                    for(int p=0; p<2; p++){
                        // exists x in [lo,hi] with x%2==p ?
                        ll x = (lo % 2 == p) ? lo : lo + 1;
                        if(x > hi) continue;
                        bool ok = true;
                        if(!eL.empty() && !eR.empty()){
                            CHT cht;
                            for(int j=(int)eR.size(); j>=1; j--){
                                ll V = eR[j-1] - F - L;
                                V += (V + p) & 1;
                                cht.addLine(-(ll)j, V);
                            }
                            for(int i=1; i<=(int)eL.size(); i++){
                                ll U = eL[i-1] - F - L;
                                U += (U + p) & 1;
                                if(U + cht.query(2LL*i) > 0){ ok = false; break; }
                            }
                        }
                        if(ok) return true;
                    }
                    return false;
                };
                ans = -1;
                for(ll L = L0; L <= L0 + 3; L++){
                    if(feasible(L)){ ans = L; break; }
                }
                if(ans < 0){
                    // safety fallback: binary search
                    ll lo = L0 + 4, hi = (ll)n*(n-1);
                    while(lo < hi){
                        ll mid = (lo + hi) / 2;
                        if(feasible(mid)) hi = mid; else lo = mid + 1;
                    }
                    ans = lo;
                }
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
