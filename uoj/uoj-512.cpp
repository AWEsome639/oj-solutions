// UOJ #512 【JOISC2020】应对方案 (Treatment)
// Model: alive(survivor) set R_0=[1,N]; each day noon R = dilate(R) (clamped [1,N]);
// night of day d: R \= union of chosen intervals with T=d.  All cured at end <=> R empty.
// Exact: (a) all T equal -> min-cost interval cover at day 1
//        (b) M<=16 -> bitmask enumeration + faithful interval simulation
// (c) otherwise -> conservative "shrunken-interval" cover over candidate last-day D
//        (sound: never claims a cheaper-than-true cost, but may be non-optimal / -1)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

int N, M;
struct Tr { ll t, l, r, c; };
vector<Tr> tr;

// ---------- alive-set interval simulation ----------
typedef pair<ll,ll> seg;
static void dilateVec(vector<seg>&v, ll g){
    for (auto &s : v){ s.first = max(1LL, s.first - g); s.second = min((ll)N, s.second + g); }
}
static void mergeVec(vector<seg>&v){
    if (v.empty()) return;
    sort(v.begin(), v.end());
    vector<seg> o; o.push_back(v[0]);
    for (size_t i=1;i<v.size();++i){
        if (v[i].first <= o.back().second + 1) o.back().second = max(o.back().second, v[i].second);
        else o.push_back(v[i]);
    }
    v.swap(o);
}
// subtract merged sorted list sub from v
static void subtractVec(vector<seg>&v, vector<seg>&sub){
    if (sub.empty() || v.empty()) return;
    vector<seg> o;
    size_t j=0;
    for (auto &s : v){
        ll cur = s.first;
        while (j < sub.size() && sub[j].second < cur) ++j;
        size_t k = j;
        while (k < sub.size() && sub[k].first <= s.second){
            if (sub[k].first > cur) o.push_back({cur, sub[k].first-1});
            cur = max(cur, sub[k].second + 1);
            if (cur > s.second) break;
            ++k;
        }
        if (cur <= s.second) o.push_back({cur, s.second});
    }
    v.swap(o);
}
// returns true if all cured; days chosen sorted ascending
static bool simulate(const vector<int>& chosen){
    vector<seg> R; R.push_back({1, N});
    ll prev = 1;
    for (int id : chosen){
        ll d = tr[id].t;
        dilateVec(R, d - prev);          // noon of days prev+1 .. d (day prev's night already done)
        vector<seg> u; u.push_back({tr[id].l, tr[id].r});
        mergeVec(u);
        subtractVec(R, u);
        if (R.empty()) return true;
        prev = d;
    }
    return R.empty();
}

// ---------- generic min-cost interval cover ----------
// dp[b] = min cost of a chain covering [1..b]; need suffix-min over b >= a-1.
struct SegMin {
    int n; vector<ll> t;
    void init(int n_){ n=1; while(n<n_) n<<=1; t.assign(2*n, INF); }
    void upd(int p, ll v){ p+=n; if (v < t[p]) t[p]=v; for(p>>=1; p; p>>=1){ ll nv=min(t[2*p], t[2*p+1]); if (nv==t[p]) break; t[p]=nv; } }
    ll qry(int l, int r){ ll res=INF; for(l+=n, r+=n+1; l<r; l>>=1, r>>=1){ if(l&1) res=min(res,t[l++]); if(r&1) res=min(res,t[--r]); } return res; }
};
static ll coverCost(vector<array<ll,3>> ivs){
    vector<ll> key; key.push_back(0); key.push_back(N);
    for (auto &e : ivs){ key.push_back(e[0]-1); key.push_back(e[1]); }
    sort(key.begin(), key.end()); key.erase(unique(key.begin(), key.end()), key.end());
    int K = key.size();
    SegMin st; st.init(K);
    st.upd(lower_bound(key.begin(), key.end(), 0) - key.begin(), 0);
    sort(ivs.begin(), ivs.end(), [](const array<ll,3>&x, const array<ll,3>&y){ return x[0] < y[0]; });
    for (auto &e : ivs){
        ll a = e[0], b = e[1], c = e[2];
        if (b < a) continue;
        int ia = lower_bound(key.begin(), key.end(), a-1) - key.begin();
        ll q = st.qry(ia, K-1);
        if (q >= INF) continue;
        int ib = lower_bound(key.begin(), key.end(), b) - key.begin();
        st.upd(ib, q + c);
    }
    int in = lower_bound(key.begin(), key.end(), (ll)N) - key.begin();
    return st.qry(in, in);
}

// ---------- exact enumeration (M<=16) ----------
static ll solveSmall(){
    // group treatments by day once
    vector<ll> days; for (auto &e : tr) days.push_back(e.t);
    sort(days.begin(), days.end()); days.erase(unique(days.begin(), days.end()), days.end());
    ll best = INF;
    for (int mask = 1; mask < (1<<M); ++mask){
        ll cost = 0; vector<int> chosen;
        for (int i=0;i<M;++i) if (mask>>i&1){ cost += tr[i].c; chosen.push_back(i); }
        if (cost >= best) continue;
        sort(chosen.begin(), chosen.end(), [](int x,int y){ return tr[x].t < tr[y].t; });
        if (simulate(chosen)) best = cost;
    }
    return best;
}

int main(){
    if (scanf("%d %d", &N, &M) != 2) return 0;
    tr.resize(M);
    for (int i=0;i<M;++i){
        long long t,l,r,c;
        if (scanf("%lld %lld %lld %lld", &t,&l,&r,&c) != 4) return 0;
        tr[i] = {t,l,r,c};
    }
    // (a) all same day -> exact cover
    bool same = true;
    for (int i=1;i<M;++i) if (tr[i].t != tr[0].t) same = false;
    if (same){
        vector<array<ll,3>> ivs;
        for (auto &e : tr) ivs.push_back({e.l, e.r, e.c});
        ll ans = coverCost(ivs);
        printf("%lld\n", ans >= INF ? -1LL : ans);
        return 0;
    }
    // (b) exact enumeration
    if (M <= 16){
        ll ans = solveSmall();
        printf("%lld\n", ans >= INF ? -1LL : ans);
        return 0;
    }
    // (c) conservative shrunken-interval cover over candidate last day
    vector<ll> ds; for (auto &e : tr) ds.push_back(e.t);
    sort(ds.begin(), ds.end()); ds.erase(unique(ds.begin(), ds.end()), ds.end());
    vector<ll> cand;
    if ((int)ds.size() <= 1200) cand = ds;
    else { ll step = ds.size()/1200; for (size_t i=0;i<ds.size(); i+=step) cand.push_back(ds[i]); cand.push_back(ds.back()); }
    ll best = INF;
    for (ll D : cand){
        vector<array<ll,3>> ivs;
        for (auto &e : tr){
            if (e.t > D) continue;
            ll s = D - e.t;
            ll a = (e.l == 1) ? 1 : e.l + s;
            ll b = (e.r == N) ? (ll)N : e.r - s;
            if (a <= b) ivs.push_back({a, b, e.c});
        }
        ll v = coverCost(ivs);
        if (v < best) best = v;
    }
    printf("%lld\n", best >= INF ? -1LL : best);
    return 0;
}
