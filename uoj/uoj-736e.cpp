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


/* ---------------- 压缩邻接上的最大权匹配（M>16 的第二条路） ----------------
   hub 只是「按名字分桶」的查找加速：桶里的元素仍是**原始右点编号**，
   匹配数组 mO_/mI_ 里存的也是**原始左 → 原始右**的配对，hub 从不进入匹配本身，
   也不存在任何「流经过 hub 再配对」的还原步骤 ⇒ 不可能出现入流/出流配对变短。
   权重只有 1/2：先在「2 分边」上求最大匹配（每个左点只有唯一一个 key，
   组内自由竞争 ⇒ 桶内贪心即最大），再在剩余自由点上对「1 分边」求最大匹配
   （压缩桶上的 Kuhn 增广，桶内 right 按需要逐个落实成原始配对）。          */
static vector<vector<int>> HB_;          // hub -> 桶内右点（原始编号）
static vector<int> freeCnt_, freePtr_;   // 桶内空闲右点数 / 查找游标
static vector<int> mO_, mI_;             // mO_[x]=原始右点, mI_[v]=原始左点
static vector<int> hubSeen_, rSeen_;
static int stamp_ = 0;
static unordered_set<long long> banned_; // 禁止的原始配对 (x,v)，用于破环重解

static inline long long banKey(int x,int v){ return (long long)x*M + v; }

static void freeDec(int v){              // 右点 v 被占用 ⇒ 所属桶空闲数减一
    if(typ_[v]==1) freeCnt_[men_[v]]--;
    freeCnt_[N+au_[v]]--;
}

static bool dfs1(int x){
    int hs[2];
    hs[0] = au_[x];                                  // 桶 A：typ==1 且 men==au[x]
    hs[1] = (typ_[x]==2 ? N+men_[x] : -1);           // 桶 B：au==men[x]
    for(int i=0;i<2;i++){
        int h=hs[i]; if(h<0) continue;
        if(hubSeen_[h]==stamp_) continue;
        hubSeen_[h]=stamp_;
        if(freeCnt_[h]>0){                           // 桶里还有空闲右点：直接落实原始配对
            int pick=-1;
            for(size_t p=freePtr_[h]; p<HB_[h].size(); p++){
                int v=HB_[h][p];
                if(mI_[v]>=0) continue;
                if(!banned_.empty() && banned_.count(banKey(x,v))) continue;
                pick=v; freePtr_[h]=p; break;
            }
            if(pick>=0){
                mO_[x]=pick; mI_[pick]=x; freeDec(pick);
                return true;
            }
        }
        for(int v : HB_[h]){                         // 桶被占满：沿原始右点递归找增广
            if(rSeen_[v]==stamp_) continue;
            rSeen_[v]=stamp_;
            int y=mI_[v]; if(y<0) continue;
            if(!banned_.empty() && banned_.count(banKey(x,v))) continue;
            if(dfs1(y)){ mO_[x]=v; mI_[v]=x; return true; }
        }
    }
    return false;
}

/* 求一次最大权匹配，返回 2*A+B（严格上界值）；A 为 2 分边数，B 为 1 分边数 */
static int matchCore(int ord){
    HB_.assign(2*N, {});
    for(int v=0;v<M;v++){
        if(typ_[v]==1) HB_[men_[v]].push_back(v);
        HB_[N+au_[v]].push_back(v);
    }
    mO_.assign(M,-1); mI_.assign(M,-1);
    /* ① 2 分边：左 x(楼上型) 的唯一 key = (au[x],men[x])；
         右 v(楼下型) 的唯一 key = (au[v],men[v])。单桶竞争 ⇒ 桶内贪心即最大。 */
    unordered_map<long long,int> keyId; keyId.reserve(M*2+7);
    vector<vector<int>> rbk, lbk;
    for(int v=0;v<M;v++) if(typ_[v]==1){
        long long k=k2(au_[v],men_[v]);
        auto it=keyId.find(k);
        if(it==keyId.end()){ keyId.emplace(k,(int)rbk.size()); rbk.push_back({v}); }
        else rbk[it->second].push_back(v);
    }
    for(int x=0;x<M;x++) if(typ_[x]==2){
        long long k=k2(men_[x],au_[x]);
        auto it=keyId.find(k); if(it==keyId.end()) continue;
        int id=it->second;
        if(lbk.size()<=rbk.size()) lbk.resize(rbk.size());
        lbk[id].push_back(x);
    }
    lbk.resize(rbk.size());
    int A=0;
    {
        vector<size_t> lp(rbk.size(),0);
        for(int kk=0;kk<M;kk++){
            int x = (ord==0? kk : (ord==1? M-1-kk : (kk%2==0? kk/2 : M-1-kk/2)));
            if(x<0||x>=M) continue;
            if(typ_[x]!=2) continue;
            long long k=k2(men_[x],au_[x]);
            auto it=keyId.find(k); if(it==keyId.end()) continue;
            int id=it->second;
            size_t &p=lp[id];
            int v=-1;
            while(p<rbk[id].size()){
                int w=rbk[id][p++];
                if(mI_[w]>=0) continue;
                if(!banned_.empty() && banned_.count(banKey(x,w))) continue;
                v=w; break;
            }
            if(v<0) continue;
            mO_[x]=v; mI_[v]=x; A++;
        }
    }
    /* ② 1 分边：在剩余自由点上跑压缩桶 Kuhn（桶内逐个落实成原始配对） */
    freeCnt_.assign(2*N,0);
    for(int v=0;v<M;v++){
        if(mI_[v]>=0){ mO_[mI_[v]]=v; continue; }
        if(typ_[v]==1) freeCnt_[men_[v]]++;
        freeCnt_[N+au_[v]]++;
    }
    freePtr_.assign(2*N,0);
    hubSeen_.assign(2*N,0); rSeen_.assign(M,0); stamp_=0;
    int B=0;
    for(int kk=0;kk<M;kk++){
        int x = (ord==0? kk : (ord==1? M-1-kk : (kk%2==0? kk/2 : M-1-kk/2)));
        if(x<0||x>=M) continue;
        if(mO_[x]>=0) continue;
        stamp_++;
        if(dfs1(x)) B++;
    }
    return 2*A+B;
}

/* 在匹配 mO_ 里找环；每个环返回其边「起点」列表，按 credit 升序（最便宜的可禁边在前） */
static void collectCycles(vector<vector<int>>& out){
    vector<int> nx(M,-1);
    for(int x=0;x<M;x++) if(mO_[x]>=0) nx[x]=mO_[x];
    vector<char> st(M,0);
    for(int s=0;s<M;s++){
        if(st[s]) continue;
        vector<int> path; int u=s;
        while(u>=0 && !st[u]){ st[u]=1; path.push_back(u); u=nx[u]; }
        if(u>=0 && st[u]==1){
            int pos=-1; for(size_t i=0;i<path.size();i++) if(path[i]==u){ pos=(int)i; break; }
            if(pos>=0){
                vector<int> e;
                for(size_t i=pos;i<path.size();i++){ int a=path[i]; if(nx[a]<0) continue; e.push_back(a); }
                sort(e.begin(), e.end(), [&](int A,int B){ return credit(A,nx[A]) < credit(B,nx[B]); });
                out.push_back(e);
            }
        }
        for(int x : path) st[x]=2;
    }
}

/* 用匹配还原排列：链覆盖 → 破环 → 接链；返回真实得分
   破环会丢分，所以对环反复「禁掉环里最便宜的一条边再解」，直到匹配无环或值下降。 */
static int buildMatchPerm(std::vector<int>& perm, int ord, int* ubOut){
    banned_.clear();
    int ub = matchCore(ord);
    if(ubOut) *ubOut = ub;
    /* 无环 ⇒ 还原后得分必然等于上界 ub（链内边全保留、接链只加不减）。
       有环就逐环试禁：每环按 credit 升序试它的一条边，禁掉后匹配值仍 == ub 就接受。 */
    int budget = 24;                     // 有限次重解（搜索预算常量，不是规模闸）
    for(int round=0; round<5 && budget>0; round++){
        vector<vector<int>> cyc;
        collectCycles(cyc);
        if(cyc.empty()) break;
        bool prog=false;
        /* 先试「把所有环的最便宜边一起禁掉」——一步消掉多个环，值不降就收下 */
        {
            vector<long long> all;
            for(size_t c=0;c<cyc.size();c++){
                int x=cyc[c][0]; if(mO_[x]<0) continue;
                all.push_back(banKey(x,mO_[x]));
            }
            if(!all.empty()){
                for(long long k : all) banned_.insert(k);
                budget--;
                int nv = matchCore(ord);
                if(nv==ub){ prog=true; }
                else { for(long long k : all) banned_.erase(k); }
            }
        }
        /* 逐环试禁边：单条、两条、三条组合，值不降就接受 */
        if(!prog){
            for(size_t c=0;c<cyc.size() && budget>0 && !prog;c++){
                vector<int> xs(cyc[c].begin(), cyc[c].begin()+min<size_t>(cyc[c].size(),5));
                for(size_t sz=1; sz<=3 && sz<=xs.size() && budget>0 && !prog; sz++){
                    vector<int> idx(sz); for(size_t i=0;i<sz;i++) idx[i]=(int)i;
                    while(budget>0 && !prog){
                        vector<long long> ks;
                        bool ok=true;
                        for(size_t i=0;i<sz;i++){ int x=xs[idx[i]]; if(mO_[x]<0){ ok=false; break; } ks.push_back(banKey(x,mO_[x])); }
                        if(ok){
                            for(long long k : ks) banned_.insert(k);
                            budget--;
                            int nv = matchCore(ord);
                            if(nv==ub){ prog=true; break; }
                            for(long long k : ks) banned_.erase(k);
                        }
                        /* 下一个组合 */
                        int i=(int)sz-1;
                        while(i>=0 && idx[i]==(int)(xs.size()-sz)+(int)i) i--;
                        if(i<0) break;
                        idx[i]++; for(int j=i+1;j<(int)sz;j++) idx[j]=idx[j-1]+1;
                    }
                }
            }
        }
        if(!prog) break;
    }
    if(!banned_.empty()) matchCore(ord);             // 让 mO_ 与已接受的禁边一致

    /* 用最终匹配（可能已无环）还原排列 */
    vector<int> nx(M,-1), pv(M,-1);
    for(int x=0;x<M;x++) if(mO_[x]>=0){ nx[x]=mO_[x]; pv[mO_[x]]=x; }
    vector<char> st(M,0);
    for(int s=0;s<M;s++){
        if(st[s]) continue;
        vector<int> path; int u=s;
        while(u>=0 && !st[u]){ st[u]=1; path.push_back(u); u=nx[u]; }
        if(u>=0 && st[u]==1){
            int pos=-1; for(size_t i=0;i<path.size();i++) if(path[i]==u){ pos=(int)i; break; }
            if(pos>=0){
                int bw=-1,bx=-1;
                for(size_t i=pos;i<path.size();i++){
                    int a=path[i],b=nx[a]; if(b<0) continue;
                    int w=credit(a,b);
                    if(bx<0||w<bw){ bw=w; bx=a; }
                }
                if(bx>=0){ pv[nx[bx]]=-1; nx[bx]=-1; }
            }
        }
        for(int x : path) st[x]=2;
    }
    vector<int> head,tail;
    for(int x=0;x<M;x++) if(pv[x]<0) head.push_back(x);
    for(size_t i=0;i<head.size();i++){ int t=head[i]; while(nx[t]>=0) t=nx[t]; tail.push_back(t); }
    size_t K=head.size();
    perm.clear(); perm.reserve(M);
    vector<char> done(K,0);
    for(size_t i=0;i<K;i++){
        if(done[i]) continue;
        done[i]=1;
        int t=tail[i];
        for(int x=head[i]; x>=0; x=nx[x]) perm.push_back(x);
        while(true){
            int best=-1,bs=-1;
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
    int sc=0;
    for(int i=0;i+1<M;i++) sc += credit(perm[i],perm[i+1]);

    return sc;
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
    /* 第二条路：压缩桶上的最大权匹配 → 链覆盖 → 破环 → 接链 */
    /* 无规模闸：匹配走的是 O(M + Σ桶) 的压缩邻接，满规模同样开关。 */
    for(int ord=0; ord<3; ord++){
        vector<int> perm; int ub=-1;
        banned_.clear();
        int sc = buildMatchPerm(perm, ord, &ub);
        if(sc<0) continue;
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
