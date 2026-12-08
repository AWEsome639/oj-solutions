// UOJ #47 【清华集训2014】文学
// 模型：n 个半平面 a_i x + b_i y <= c_i，代价 w_i；p 个书点。
// 选子集 S，使每个书点至少被一个选中半平面覆盖，最小化 sum w_i；无解输出 -1。
// 方法：精确最小权集合覆盖（支配剪枝 + 分支定界）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static int n, p;
static vector<ll> a, b, c, w;
static vector<vector<int> > cov;      // cov[j] = 覆盖点 j 的方案（按 w 升序）
static vector<array<unsigned long long,2> > mask; // 方案覆盖点集
static ll best;
static vector<array<unsigned long long,2> > pw;   // 前缀? 不用

static inline bool has(const array<unsigned long long,2>&m,int j){
    return (m[j>>6] >> (j&63)) & 1ULL;
}
static inline array<unsigned long long,2> sub3(const array<unsigned long long,2>&x,
                                              const array<unsigned long long,2>&y){
    array<unsigned long long,2> r; r[0]=x[0]&~y[0]; r[1]=x[1]&~y[1]; return r;
}
static inline bool empty2(const array<unsigned long long,2>&x){ return x[0]==0&&x[1]==0; }

static void dfs(array<unsigned long long,2> unc, ll cost){
    if (empty2(unc)) { if (cost < best) best = cost; return; }
    if (cost >= best) return;
    // 选未覆盖点中可选方案最少的
    int bj=-1, bc=INT_MAX;
    for (int j=0;j<p;j++) if (has(unc,j)) {
        int cnt=0;
        for (size_t t=0;t<cov[j].size();t++) if (w[cov[j][t]] < best-cost) cnt++;
        if (cnt<bc) { bc=cnt; bj=j; if (cnt<=1) break; }
    }
    if (bj<0 || bc==0) return;
    // 下界：每个未覆盖点的最便宜可用方案，取最大者
    ll lb=0; bool any=false;
    for (int j=0;j<p;j++) if (has(unc,j)) {
        ll m=LLONG_MAX;
        for (size_t t=0;t<cov[j].size();t++){ int id=cov[j][t]; if (w[id]<m) { m=w[id]; break; } }
        if (m==LLONG_MAX) return;
        if (m>lb) lb=m; any=true;
    }
    if (any && cost+lb>=best) return;
    vector<int> opts;
    for (size_t t=0;t<cov[bj].size();t++){ int id=cov[bj][t]; if (cost+w[id]<best) opts.push_back(id); }
    sort(opts.begin(),opts.end(),[](int x,int y){return w[x]<w[y];});
    for (size_t t=0;t<opts.size();t++){
        int id=opts[t];
        dfs(sub3(unc,mask[id]), cost+w[id]);
        // 同一覆盖集合里更贵的方案在更便宜者已试过后可直接丢（同 mask 只留最便宜）
    }
}

int main(){
    if (scanf("%d %d",&n,&p)!=2) return 0;
    if (n<1||p<1||n>100000||p>100000) { fprintf(stderr,"bad n,p\n"); abort(); }
    a.resize(n); b.resize(n); c.resize(n); w.resize(n);
    for (int i=0;i<n;i++){
        long long ai,bi,ci,wi;
        if (scanf("%lld %lld %lld %lld",&ai,&bi,&ci,&wi)!=4) { fprintf(stderr,"bad scheme\n"); abort(); }
        if (ai<-1000000||ai>1000000||bi<-1000000||bi>1000000||ci<-1000000||ci>1000000){fprintf(stderr,"range a/b/c\n");abort();}
        if (wi<=0||wi>1000000){fprintf(stderr,"range w\n");abort();}
        a[i]=ai;b[i]=bi;c[i]=ci;w[i]=wi;
    }
    vector<pair<ll,ll> > pts(p);
    for (int j=0;j<p;j++){
        long long x,y;
        if (scanf("%lld %lld",&x,&y)!=2) { fprintf(stderr,"bad point\n"); abort(); }
        if (x<-1000000||x>1000000||y<-1000000||y>1000000){fprintf(stderr,"range xy\n");abort();}
        pts[j]=make_pair(x,y);
    }
    // 原始覆盖集合
    vector<array<unsigned long long,2> > m0(n);
    for (int i=0;i<n;i++){
        m0[i][0]=m0[i][1]=0;
        for (int j=0;j<p;j++){
            __int128 v = (__int128)a[i]*pts[j].first + (__int128)b[i]*pts[j].second;
            if (v <= (__int128)c[i]) m0[i][j>>6] |= 1ULL<<(j&63);
        }
    }
    // 可行性
    for (int j=0;j<p;j++){
        bool ok=false;
        for (int i=0;i<n;i++) if (has(m0[i],j)) { ok=true; break; }
        if (!ok) { printf("-1\n"); return 0; }
    }
    // 去重：相同 mask 只留最便宜
    vector<int> keep;
    {
        map<pair<unsigned long long,unsigned long long>,int> mp;
        for (int i=0;i<n;i++){
            pair<unsigned long long,unsigned long long> key = make_pair(m0[i][0],m0[i][1]);
            map<pair<unsigned long long,unsigned long long>,int>::iterator it = mp.find(key);
            if (it==mp.end()) mp[key]=i;
            else if (w[i] < w[it->second]) it->second = i;
        }
        for (map<pair<unsigned long long,unsigned long long>,int>::iterator it=mp.begin(); it!=mp.end(); ++it) keep.push_back(it->second);
    }
    // 支配剪枝：mask_i 包含于 mask_j 且 w_j<=w_i ⇒ 删 i
    sort(keep.begin(),keep.end(),[](int x,int y){return w[x]<w[y];});
    vector<int> use;
    for (size_t ii=0; ii<keep.size(); ii++){
        int i=keep[ii]; bool dom=false;
        for (size_t kk=0; kk<use.size(); kk++){
            int j=use[kk];
            // mask[i] ⊆ mask[j] ?
            if (((m0[i][0]&~m0[j][0])==0) && ((m0[i][1]&~m0[j][1])==0) && w[j]<=w[i]) { dom=true; break; }
        }
        if (!dom) use.push_back(i);
    }
    int nn = (int)use.size();
    vector<array<unsigned long long,2> > m2(nn); vector<ll> w2(nn);
    for (int i=0;i<nn;i++){ m2[i]=m0[use[i]]; w2[i]=w[use[i]]; }
    n = nn; mask = m2; w = w2;
    cov.assign(p, vector<int>());
    for (int j=0;j<p;j++) for (int i=0;i<n;i++) if (has(mask[i],j)) cov[j].push_back(i);
    for (int j=0;j<p;j++) sort(cov[j].begin(),cov[j].end(),[](int x,int y){return w[x]<w[y];});
    best = LLONG_MAX;
    array<unsigned long long,2> all; all[0]=all[1]=0;
    for (int j=0;j<p;j++) all[j>>6] |= 1ULL<<(j&63);
    dfs(all,0);
    if (best==LLONG_MAX) printf("-1\n"); else printf("%lld\n",best);
    return 0;
}
