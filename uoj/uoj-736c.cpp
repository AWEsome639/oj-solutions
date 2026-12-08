// UOJ #736 【统一省选2022】学术社区 — b 版
// M<=16: 精确状压 DP（与 a 版同一实现）
// M>16 : 槽位归属构造
//         ① +2 对预锁：U(a,b) 紧接 L(b,a) 先配成原子块（避免被 +1 抢走伙伴）
//         ② +1 贪心接链：尾部是楼上型时先花掉它的「后继槽」，再考虑楼下型的前驱槽
//         ③ 链合并：按槽位归属逐跳取最大即时收益（2 分 > 1 分），O(M) 摊还
// 得分一律由最终排列逐位复算，不做任何补数、不 clamp。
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

/* ---------------- 槽位归属构造（M>16） ---------------- */
struct Deq { vector<int> v; size_t p; Deq():p(0){} };
static vector<int> nxt_, chHead_, chTail_, blockPre_;
static vector<char> chAlive_, used_;
static vector<Deq> mapLm_, mapAmy_;
static unordered_map<long long,Deq> map2_;

static inline long long k2(int a,int m){ return (long long)a*N + m; }

static int takeLm(int m, int self){
    if(m<0||m>=N) return -1;
    Deq &d = mapLm_[m];
    while(d.p<d.v.size()){
        int c=d.v[d.p];
        if(!chAlive_[c] || c==self){ d.p++; continue; }
        d.p++; return c;
    }
    return -1;
}
static int takeAmy(int a, int self){
    if(a<0||a>=N) return -1;
    Deq &d = mapAmy_[a];
    while(d.p<d.v.size()){
        int c=d.v[d.p];
        if(!chAlive_[c] || c==self){ d.p++; continue; }
        d.p++; return c;
    }
    return -1;
}
static int take2(int a,int m, int self){
    if(a<0||a>=N||m<0||m>=N) return -1;
    auto it = map2_.find(k2(a,m));
    if(it==map2_.end()) return -1;
    Deq &d = it->second;
    while(d.p<d.v.size()){
        int c=d.v[d.p];
        if(!chAlive_[c] || c==self){ d.p++; continue; }
        d.p++; return c;
    }
    return -1;
}

static void linkChain(int A,int B){          // A 链后接 B 链，O(1)
    nxt_[chTail_[A]] = chHead_[B];
    chTail_[A] = chTail_[B];
    chAlive_[B] = 0;
    if(blockPre_[B]>=0) blockPre_[A] = blockPre_[B];   // 仅为统计：块归属
}

static int buildBig(vector<int>& perm, int variant){
    used_.assign(M,0);
    nxt_.assign(M,-1);
    chHead_.clear(); chTail_.clear(); chAlive_.clear(); blockPre_.assign(M,-1);
    int C = N;
    vector<vector<int>> byAuU(C), byAuA(C), byAuL(C), byMenL(C);
    vector<size_t> pU(C,0), pA(C,0), pL(C,0), pML(C,0);
    for(int i=0;i<M;i++){
        if(typ_[i]==1){ byAuL[au_[i]].push_back(i); byMenL[men_[i]].push_back(i); }
        else if(typ_[i]==2) byAuU[au_[i]].push_back(i);
        else byAuA[au_[i]].push_back(i);
    }
    auto takeFrom=[&](vector<int>&v, size_t&p)->int{
        while(p<v.size() && used_[v[p]]) p++;
        if(p>=v.size()) return -1;
        int id=v[p]; p++; return id;
    };
    // ① +2 原子块：U(a,b) 后紧接 L(b,a)（variant 3 关闭，作对照）
    if(variant!=3){
        unordered_map<long long, vector<int>> Lmap;
        Lmap.reserve(M*2+7);
        for(int i=0;i<M;i++) if(typ_[i]==1) Lmap[k2(au_[i],men_[i])].push_back(i);
        unordered_map<long long, size_t> Lptr;
        for(int u=0;u<M;u++){
            if(typ_[u]!=2) continue;
            long long key = k2(men_[u], au_[u]);
            auto it=Lmap.find(key);
            if(it==Lmap.end()) continue;
            vector<int> &v=it->second; size_t &p=Lptr[key];
            while(p<v.size() && used_[v[p]]) p++;
            if(p>=v.size()) continue;
            int w=v[p]; p++;
            used_[u]=used_[w]=1; nxt_[u]=w;
            int cid=(int)chHead_.size();
            chHead_.push_back(u); chTail_.push_back(w); chAlive_.push_back(1);
            blockPre_[cid]=cid;
        }
    }
    // ② +1 贪心接链；起点顺序：楼上型 > 学术 > 楼下型
    auto startChain=[&](int st){
        used_[st]=1;
        int cid=(int)chHead_.size();
        chHead_.push_back(st); chTail_.push_back(st); chAlive_.push_back(1);
        int u=st;
        while(true){
            int pick=-1;
            if(typ_[u]==2){                       // 先花掉 tail 的后继槽（每层 1 分）
                int m=men_[u];
                if(variant==1){
                    pick=takeFrom(byAuL[m],pL[m]);
                    if(pick<0) pick=takeFrom(byAuA[m],pA[m]);
                    if(pick<0) pick=takeFrom(byAuU[m],pU[m]);
                }else{
                    pick=takeFrom(byAuU[m],pU[m]);
                    if(pick<0) pick=takeFrom(byAuA[m],pA[m]);
                    if(pick<0) pick=takeFrom(byAuL[m],pL[m]);
                }
            }
            if(pick<0) pick=takeFrom(byMenL[au_[u]],pML[au_[u]]);   // 楼下型的前驱槽（1 分）
            if(pick<0) break;
            used_[pick]=1; nxt_[u]=pick; chTail_[cid]=pick; u=pick;
        }
    };
    static const int phOrd[5][3] = {{2,0,1},{1,0,2},{2,1,0},{2,0,1},{2,0,1}};
    for(int ph=0; ph<3; ph++){
        int want = phOrd[variant][ph];
        for(int i=0;i<M;i++){
            if(used_[i] || typ_[i]!=want) continue;
            startChain(i);
        }
    }
    // ③ 链合并：按槽位取最大即时收益
    mapLm_.assign(C,Deq()); mapAmy_.assign(C,Deq()); map2_.clear();
    int K=(int)chHead_.size();
    for(int c=0;c<K;c++){
        int h=chHead_[c];
        if(typ_[h]==1){ mapLm_[men_[h]].v.push_back(c); map2_[k2(au_[h],men_[h])].v.push_back(c); }
        else mapAmy_[au_[h]].v.push_back(c);
    }
    for(int ci=0;ci<K;ci++){
        int c = (variant==4? K-1-ci : ci);
        if(!chAlive_[c]) continue;
        while(true){
            int t=chTail_[c], b=-1;
            if(typ_[t]==2){
                b = take2(men_[t], au_[t], c);            // 2 分：两个槽同时落地
                if(b<0) b = takeAmy(men_[t], c);          // 1 分：tail 的后继槽
            }
            if(b<0) b = takeLm(au_[t], c);                // 1 分：head 的前驱槽
            if(b<0) break;
            linkChain(c,b);
        }
    }
    perm.clear(); perm.reserve(M);
    for(int c=0;c<K;c++){
        if(!chAlive_[c]) continue;
        for(int x=chHead_[c]; x>=0; x=nxt_[x]) perm.push_back(x);
    }
#ifdef U736_STATS
    fprintf(stderr,"[stats] M=%d chains=%d\n",M,K);
#endif
    return (int)perm.size();
}


/* ---------------- 二分图最大权匹配分支（M>16 的第二条路） ----------------
   权重只有 1/2，先对「2 分边」求最大匹配，再在剩余自由点上对「1 分边」求最大匹配。
   值 = 2*|M2| + |M1|，这是一个**严格上界**（任何排列的 M-1 个相邻位本身就是一个匹配）。
   随后把匹配还原成链覆盖，破环、接链，得到真实排列，得分一律逐位复算。       */
static vector<vector<int>> ADJ2_, ADJ1_;
static vector<int> mO_, mI_;
static vector<char> visK_;

static bool tryK(int x){
    for(int v : ADJ2_[x]){
        if(visK_[v]) continue; visK_[v]=1;
        if(mI_[v]<0 || tryK(mI_[v])){ mI_[v]=x; mO_[x]=v; return true; }
    }
    return false;
}
static bool tryK1(int x){
    for(int v : ADJ1_[x]){
        if(visK_[v]) continue; visK_[v]=1;
        if(mI_[v]<0 || tryK1(mI_[v])){ mI_[v]=x; mO_[x]=v; return true; }
    }
    return false;
}

/* 返回匹配上界值；-1 表示放弃（规模过大，回落贪心） */
static int buildMatchPerm(vector<int>& perm, int ord){
    static const long long EDGE_CAP = 6000000LL;
    ADJ2_.assign(M,{}); ADJ1_.assign(M,{});
    vector<vector<int>> byAu(N), Lm(N);
    for(int i=0;i<M;i++){
        byAu[au_[i]].push_back(i);
        if(typ_[i]==1) Lm[men_[i]].push_back(i);
    }
    long long e1=0,e2=0;
    for(int x=0;x<M;x++){
        e1 += (long long)Lm[au_[x]].size();
        if(typ_[x]==2) e1 += (long long)byAu[men_[x]].size();
    }
    if(e1 > EDGE_CAP) return -1;
    ADJ1_.assign(M,{});
    for(int x=0;x<M;x++){
        for(int v : Lm[au_[x]]) ADJ1_[x].push_back(v);
        if(typ_[x]==2) for(int v : byAu[men_[x]]) ADJ1_[x].push_back(v);
        if(typ_[x]==2){
            int c=au_[x], a=men_[x];
            for(int v : Lm[c]) if(au_[v]==a && men_[v]==c){ ADJ2_[x].push_back(v); e2++; }
        }
    }
    if(e2 > EDGE_CAP) return -1;

    mO_.assign(M,-1); mI_.assign(M,-1);
    visK_.assign(M,0);
    int A=0,B=0;
    for(int k=0;k<M;k++){
        int x = (ord==0? k : (ord==1? M-1-k : (k%2==0? k/2 : M-1-k/2)));
        if(x<0||x>=M) continue;
        fill(visK_.begin(),visK_.end(),0); if(tryK(x)) A++;
    }
    for(int k=0;k<M;k++){
        int x = (ord==0? k : (ord==1? M-1-k : (k%2==0? k/2 : M-1-k/2)));
        if(x<0||x>=M) continue;
        if(mO_[x]>=0) continue;
        fill(visK_.begin(),visK_.end(),0); if(tryK1(x)) B++;
    }

    /* 还原链覆盖：nx[x]=v 表示 x 紧接 v 之前 */
    vector<int> nx(M,-1), pv(M,-1);
    for(int x=0;x<M;x++) if(mO_[x]>=0){ nx[x]=mO_[x]; pv[mO_[x]]=x; }
    /* 破环：每个环砍掉权重最小的一条边（真实损失按 credit 计） */
    vector<char> st(M,0);
    for(int s=0;s<M;s++){
        if(st[s]) continue;
        vector<int> path; int u=s;
        while(u>=0 && !st[u]){ st[u]=1; path.push_back(u); u=nx[u]; }
        if(u>=0 && st[u]==1){
            int pos=-1; for(size_t i=0;i<path.size();i++) if(path[i]==u){ pos=(int)i; break; }
            if(pos>=0){
                int bw=-1, bx=-1;
                for(size_t i=pos;i<path.size();i++){
                    int a=path[i], b=nx[a]; if(b<0) continue;
                    int w=credit(a,b);
                    if(bx<0 || w<bw){ bw=w; bx=a; }
                }
                if(bx>=0){ pv[nx[bx]]=-1; nx[bx]=-1; }
            }
        }
        for(int x : path) st[x]=2;
    }
    /* 接链：把各条链串起来（贪心选交界得分最高的后继链，K 不大时 O(K^2)） */
    vector<int> head, tail;
    for(int x=0;x<M;x++) if(pv[x]<0) head.push_back(x);
    vector<char> alive(head.size(),1);
    for(size_t i=0;i<head.size();i++){ int t=head[i]; while(nx[t]>=0) t=nx[t]; tail.push_back(t); }
    size_t K=head.size();
    perm.clear(); perm.reserve(M);
    vector<char> done(K,0);
    for(size_t i=0;i<K;i++){
        if(done[i]) continue;
        done[i]=1;
        int t=tail[i];
        perm.clear(); /* 先搭这一条 */
        for(int x=head[i]; x>=0; x=nx[x]) perm.push_back(x);
        while(true){
            int best=-1, bs=-1;
            if(K<=4000){
                for(size_t j=0;j<K;j++){ if(done[j]) continue; int w=credit(t,head[j]); if(w>bs){ bs=w; best=(int)j; } }
            }else{
                for(size_t j=0;j<K;j++) if(!done[j]){ best=(int)j; break; }
            }
            if(best<0) break;
            done[best]=1;
            for(int x=head[best]; x>=0; x=nx[x]) perm.push_back(x);
            t=tail[best];
        }
    }
    if((int)perm.size()!=M) return -1;
    (void)alive;
    return 2*A+B;
}

static void solve_big(){
    vector<int> best; int bestScore=-1;
    static const int VAR[4] = {0,1,2,3};  // 贪心构造的 4 个确定性变体
    for(int v=0; v<4; v++){
        vector<int> perm;
        int got = buildBig(perm, VAR[v]);
        if(got!=M){ fprintf(stderr,"FATAL: perm size %d != M %d\n",got,M); abort(); }
        int sc=0;
        for(int i=0;i+1<M;i++) sc += credit(perm[i],perm[i+1]);
#ifdef U736_STATS
        fprintf(stderr,"[g%d] %d\n",v,sc);
#endif
        if(sc>bestScore){ bestScore=sc; best.swap(perm); }
    }
    /* 第二条路：二分图最大权匹配 → 链覆盖 → 破环 → 接链 */
    /* 规模闸：Kuhn 是 O(V*E)，满规模(单组 77777)会 TLE ⇒ 超过阈值只走贪心分支 */
    const int MATCH_MAXM = 30000;
    const int ORDMAX = (M<=MATCH_MAXM ? 3 : 0);
    for(int ord=0; ord<ORDMAX; ord++){
        vector<int> perm;
        int ub = buildMatchPerm(perm, ord);
        if(ub<0) break;
        int sc=0;
        for(int i=0;i+1<M;i++) sc += credit(perm[i],perm[i+1]);
#ifdef U736_STATS
        fprintf(stderr,"[mt%d] %d (ub=%d chains_loss=%d)\n",ord,sc,ub,ub-sc);
#endif
        if(sc>bestScore){ bestScore=sc; best.swap(perm); }
    }
    printf("%d\n", bestScore);
    for(int i=0;i<M;i++) printf("%d%c", best[i]+1, i+1==M?'\n':' ');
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
#ifdef FORCE_BIG
        solve_big();
#else
        if(M<=16) solve_small(); else solve_big();
#endif
    }
    return 0;
}
