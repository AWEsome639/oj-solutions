// UOJ #736 【统一省选2022】学术社区
// 状态：未完成全解。覆盖 M<=16 精确状压 DP；M>16 贪心构造合法排列（计数不保证最优）。
#include <bits/stdc++.h>
using namespace std;

static const int MAXM = 77777, MAXSUM = 250000;
static int T, N, M;
static vector<int> au_, men_;
static vector<char> typ_;   // 0=学术 1=楼下 2=楼上
static unordered_map<string,int> idmap;

static inline int credit(int u,int v){      // v 紧接在 u 之后产生的符合数
    int s = 0;
    if (typ_[v]==1 && men_[v]==au_[u]) s++;
    if (typ_[u]==2 && men_[u]==au_[v]) s++;
    return s;
}

static void solve_small(){
    int S = 1<<M;
    vector<int> dp((size_t)S*M, -1);
    vector<signed char> pre((size_t)S*M, -1);
    for(int i=0;i<M;i++) dp[(size_t)(1<<i)*M + i] = 0;
    for(int mask=1; mask<S; mask++){
        size_t base=(size_t)mask*M;
        for(int last=0; last<M; last++){
            if(!(mask>>last&1)) continue;
            int cur = dp[base+last];
            if(cur<0) continue;
            for(int nx=0; nx<M; nx++){
                if(mask>>nx&1) continue;
                int nm = mask|(1<<nx);
                int val = cur + credit(last,nx);
                size_t pos = (size_t)nm*M+nx;
                if(val > dp[pos]){ dp[pos]=val; pre[pos]=(signed char)last; }
            }
        }
    }
    int full=S-1, best=-1, bl=-1;
    for(int last=0;last<M;last++){ int v=dp[(size_t)full*M+last]; if(v>best){best=v;bl=last;} }
    vector<int> perm; int mask=full, last=bl;
    while(last>=0){
        perm.push_back(last);
        signed char p = pre[(size_t)mask*M+last];
        mask ^= (1<<last);
        last = p;
    }
    reverse(perm.begin(), perm.end());
    printf("%d\n", best);
    for(int i=0;i<M;i++) printf("%d%c", perm[i]+1, i+1==M?'\n':' ');
}

static void solve_big(){
    int C = N;                                   // 用户名编号 0..N-1
    vector<char> used(M,0);
    vector<int> perm; perm.reserve(M);
    vector<vector<int>> byAu(C), byMenL(C), byMenU(C);
    for(int i=0;i<M;i++){
        byAu[au_[i]].push_back(i);
        if(typ_[i]==1) byMenL[men_[i]].push_back(i);
        if(typ_[i]==2) byMenU[men_[i]].push_back(i);
    }
    vector<size_t> pAu(C,0), pL(C,0), pU(C,0);
    // 双倍收益用：(mention,author) -> 楼下型消息表
    unordered_map<long long, vector<int>> pairL;
    pairL.reserve(M*2+7);
    for(int i=0;i<M;i++) if(typ_[i]==1) pairL[(long long)men_[i]*C + au_[i]].push_back(i);
    unordered_map<long long, size_t> pPair; pPair.reserve(M*2+7);

    auto takeVec=[&](vector<int>&v, size_t&ptr)->int{
        while(ptr<v.size() && used[v[ptr]]) ptr++;
        if(ptr>=v.size()) return -1;
        int id=v[ptr]; used[id]=1; ptr++; return id;
    };
    for(int st=0; st<M; st++){
        if(used[st]) continue;
        used[st]=1; perm.push_back(st);
        int u = st;
        while(true){
            int a = au_[u], mu = men_[u], tu = typ_[u];
            int pick=-1;
            // +2 : u 是楼上型(提到 mu)，下一个是 作者=mu 且提到 a 的楼下型
            if(tu==2 && mu>=0){
                long long key=(long long)a*C + mu;   // 楼下型消息: 提到 a、作者 mu
                auto it = pairL.find(key);
                if(it!=pairL.end()){
                    auto &v = it->second;
                    size_t &p = pPair[key];
                    while(p<v.size() && used[v[p]]) p++;
                    if(p<v.size()){ pick=v[p]; p++; }
                }
            }
            if(pick<0){ int id = takeVec(byMenL[a], pL[a]); if(id>=0) pick=id; }        // +1 楼下型
            if(pick<0 && tu==2 && mu>=0){ int id = takeVec(byAu[mu], pAu[mu]); if(id>=0) pick=id; } // +1 楼上型
            if(pick<0) break;
            used[pick]=1; perm.push_back(pick); u = pick;
        }
    }
    for(int i=0;i<M;i++) if(!used[i]) perm.push_back(i);
    int cnt=0;
    for(int i=0;i+1<M;i++) cnt += credit(perm[i], perm[i+1]);
    printf("%d\n", cnt);
    for(int i=0;i<M;i++) printf("%d%c", perm[i]+1, i+1==M?'\n':' ');
}

int main(){
    if(scanf("%d",&T)!=1) abort();
    if(T<1 || T>100) abort();
    long long tot=0;
    char b1[64], b2[64], b3[64];
    for(int tc=0;tc<T;tc++){
        if(scanf("%d %d",&N,&M)!=2) abort();
        if(N<1 || M<1 || M>MAXM) abort();
        tot+=M; if(tot>MAXSUM) abort();
        vector<string> nm(N);
        idmap.clear(); idmap.reserve(N*2+7);
        for(int i=0;i<N;i++){ if(scanf("%63s",b1)!=1) abort(); nm[i]=b1; idmap.emplace(nm[i], i); }
        au_.assign(M,0); men_.assign(M,-1); typ_.assign(M,0);
        for(int i=0;i<M;i++){
            if(scanf("%63s %63s %63s", b1,b2,b3)!=3) abort();
            auto it = idmap.find(b1);
            if(it==idmap.end()) abort();
            au_[i] = it->second;
            auto jt = idmap.find(b2);
            if(jt!=idmap.end()){
                men_[i] = jt->second;
                if(!strcmp(b3,"louxia")) typ_[i]=1;
                else if(!strcmp(b3,"loushang")) typ_[i]=2;
            }
        }
        if(M<=16) solve_small(); else solve_big();
    }
    return 0;
}
