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

/* ---------------- 零损失破环（交替改接） ----------------
   事实：环上每条边的 credit 都相同（实测 T1/T19 的 41 个环全是 w=1），
   所以「禁掉最便宜那条」不但没得选，而且一禁就让最大权匹配掉 1。
   正确姿势不动匹配值、只动**谁挨着谁**：
     M1：把 a 的伙伴从 b 换成**一个作为右点空闲的 v**（权重不降）⇒ b 变自由右点，
         环 a→b→…→z→a 变成链 b→…→z→a→v（合法，且 b 成了链头）。
     M2：把 b 交给**一个作为左点空闲的 y** ⇒ a 失去出边变链尾，
         环变成链 y→b→…→z→a。
   两种改接都保持「匹配边数/权重」不变 ⇒ 得分仍是 ub，但环已经没了。
   只有当环上每条边都找不到空闲点时才退回「断开最便宜那条」（真丢分，可追溯）。 */
static vector<vector<int>> byAu_, byMen_;   // 左点按作者 / 按（楼上型的）提及者索引
static vector<int> brkPtr_;                 // 破环用的桶内游标

static void buildLeftIdx(){
    byAu_.assign(N, {});
    for(int x=0;x<M;x++) byAu_[au_[x]].push_back(x);
    byMen_.assign(N, {});
    for(int x=0;x<M;x++) if(typ_[x]==2) byMen_[men_[x]].push_back(x);
    brkPtr_.assign(2*N, 0);
}

/* ★ 交替路改接（真正能打开自环的那一步）
   把左点 a0 换到另一个伙伴上，允许沿着「占用者」当链一路往下推：
   每推一层都要求 credit(新边) >= credit(被换掉的那条边) ⇒ **匹配总权一分不掉**；
   链尾必须落在一个「作为右点空闲」的点上 ⇒ 整条链只挪位、不丢边。
   成功后 a0 原搭档的右点由调用方释放（这就是环被打开的那一刻）。
   环内节点一律不许参与（inCyc_），所以在环外的链上重配不可能造出新环。 */
static vector<int> altLSeen_, altRSeen_;
static vector<int> inCyc_;                 // 环上节点（左右同号，都不许参与交替路）
static int altStamp_=0;
static long long altBudget_=0;
static vector<int> altFA_,altFH_,altFP_,altFV_,altFN_;

static bool altRecover(int a0,int w0){
    if(altBudget_<=0) return false;
    if(++altStamp_ > 1000000000){
        fill(altLSeen_.begin(),altLSeen_.end(),0);
        fill(altRSeen_.begin(),altRSeen_.end(),0);
        altStamp_=1;
    }
    vector<int>& fA=altFA_; vector<int>& fH=altFH_; vector<int>& fP=altFP_;
    vector<int>& fV=altFV_; vector<int>& fN=altFN_;
    fA.clear(); fH.clear(); fP.clear(); fV.clear(); fN.clear();
    altLSeen_[a0]=altStamp_;
    fA.push_back(a0); fH.push_back(0); fP.push_back(0); fV.push_back(-1); fN.push_back(w0);
    while(!fA.empty()){
        int i=(int)fA.size()-1;
        int a=fA[i], h=fH[i];
        if(h>=2 || (h==1 && typ_[a]!=2)){ fA.pop_back();fH.pop_back();fP.pop_back();fV.pop_back();fN.pop_back(); continue; }
        int hh = (h==0? au_[a] : N+men_[a]);
        if(fP[i]>=(int)HB_[hh].size()){ fH[i]=h+1; fP[i]=0; continue; }
        int p=fP[i]; fP[i]=p+1;
        if(--altBudget_<0) return false;
        int v=HB_[hh][p];
        if(inCyc_[v]) continue;
        if(credit(a,v)<fN[i]) continue;
        if(altRSeen_[v]==altStamp_) continue;
        altRSeen_[v]=altStamp_;
        int y=mI_[v];
        if(y<0){                                     /* 链尾落在空闲右点：整条链平移 */
            int cur=v;
            for(int j=i;j>=0;j--){ int aj=fA[j]; mO_[aj]=cur; mI_[cur]=aj; cur=fV[j]; }
            return true;
        }
        if(inCyc_[y]) continue;
        if(altLSeen_[y]==altStamp_) continue;
        altLSeen_[y]=altStamp_;
        fA.push_back(y); fH.push_back(0); fP.push_back(0);
        fV.push_back(v); fN.push_back(credit(y,v));   /* y 的旧搭档就是 v，新边不能更差 */
    }
    return false;
}

/* M2（右点侧一步）：把右点 b 交给左点 y；y 可以已经配了人，
   只要 credit(y,b) >= credit(y,旧搭档) 就不掉值，y 的旧右点被释放。 */
static int findLeftFor(int b,int minw,int* oldOut){
    *oldOut=-1;
    for(int pass=0; pass<2; pass++){
        const vector<int>& cand = (pass==0 ? byAu_[men_[b]] : byMen_[au_[b]]);
        if(pass==0 && typ_[b]!=1) continue;            /* 桶 A 只对楼下型右点有效 */
        if(pass==1 && typ_[b]<0) continue;
        for(int y : cand){
            if(inCyc_[y]) continue;
            int w=credit(y,b);
            if(w<minw) continue;
            int old=mO_[y];
            /* 只有当 y 作为左点**空闲**时才不掉权：否则「a->b 与 y->旧」两条边
               要换成「y->b」一条，边数少 1、权重必降（实测 Δ=-1 的坑）。
               已配的 y 一律不许走这条，改走上面的交替路。 */
            if(old>=0) continue;
            *oldOut=old;
            return y;
        }
    }
    return -1;
}

/* 反复用交替路打开环；返回成功打开的环数（0 ⇒ 一个也打不开，交给兜底断边） */
static int zeroLossBreakCycles(int budget){
    int broke=0;
    altLSeen_.assign(M,0); altRSeen_.assign(M,0); altStamp_=0;
    altBudget_ = (long long)64*M + 4096;   /* 交替路搜索预算（随 M 线性，不是规模闸） */
    for(int iter=0; iter<budget; iter++){
        vector<vector<int>> cyc;
        collectCycles(cyc);
        if(cyc.empty()) break;
        inCyc_.assign(M,0);
        for(size_t c=0;c<cyc.size();c++) for(int x : cyc[c]) inCyc_[x]=1;
        bool any=false;
        for(size_t c=0;c<cyc.size();c++){
            /* 环上边已按 credit 升序；并列时逐个位置试 */
            for(size_t i=0;i<cyc[c].size();i++){
                int a=cyc[c][i];
                if(a<0||a>=M) continue;
                if(mO_[a]<0) continue;
                if(!inCyc_[a]) continue;              /* 本趟已被别的环打断 */
                int b=mO_[a];
                int wa=credit(a,b);
                if(altRecover(a,wa)){                 /* M1：交替路把 a 挪走，释放 b */
                    if(mI_[b]==a) mI_[b]=-1;
                    any=true; broke++; break;
                }
                int old=-1;
                int y=findLeftFor(b,wa,&old);         /* M2：把 b 让给 y，a 变链尾 */
                if(y>=0){
                    if(old>=0) mI_[old]=-1;
                    mO_[y]=b; mI_[b]=y;
                    if(mO_[a]==b) mO_[a]=-1;
                    any=true; broke++; break;
                }
            }
        }
        if(!any) break;
    }
    return broke;
}

/* 用当前匹配 mO_ 还原排列（链覆盖 → 兜底断边 → 接链）；返回逐位复算真实得分 */
static int assembleFrom(std::vector<int>& perm,int ub){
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

    (void)ub;
    return sc;
}

/* 用匹配还原排列：链覆盖 → 破环 → 接链；返回真实得分
   破环优先走零损失交替改接（M1/M2）；找不到空闲点才退回「断开最便宜的一条」。 */
static int buildMatchPerm(std::vector<int>& perm, int ord, int* ubOut){
    banned_.clear();
    int ub = matchCore(ord);
    if(ubOut) *ubOut = ub;
    /* 零损失破环：改接不改变匹配权重，所以 ub 不动、环却少一个 */
    buildLeftIdx();
    zeroLossBreakCycles((int)M + 8);
    /* 无环 ⇒ 还原后得分必然等于上界 ub（链内边全保留、接链只加不减）。
       有环就逐环试禁：每环按 credit 升序试它的一条边，禁掉后匹配值仍 == ub 就接受。 */
    /* 旧的「禁边重解」已删除：matchCore 会整体重解，把零损失改接全部冲掉；
       而禁边本质是丢一条边，权重必降 1（环上边全并列），补不回来。
       残留的环（找不到空闲点可改接）由下面还原处的「断开最便宜一条」兜底并如实计分。 */

    /* --- 三候选取最优（任一候选都不比单路径差，绝不 clamp、得分逐位复算） ---
       cA：只做零损失交替改接
       cB：零损失改接后再对残留环做少量「禁边重解」（e 版就在这里把样例四打满）
       cC：完全不改接（保底）                                              */
    vector<int> sO=mO_, sI=mI_;
    int bestSc=-1; vector<int> bestP;
    /* cD：e 版原招，补齐成多轮 —— 每轮把「每个环最便宜的那条边」一次性全禁掉再重解，
          只要值仍等于 ub 就收下并继续，直到无环（样例四靠这招打满 12111）。 */
    for(int round=0; round<6; round++){
        vector<vector<int>> cyc; collectCycles(cyc);
        if(cyc.empty()) break;
        vector<long long> add;
        for(size_t c=0;c<cyc.size();c++){
            if(cyc[c].empty()) continue;
            int x=cyc[c][0]; if(mO_[x]<0) continue;
            add.push_back(banKey(x,mO_[x]));
        }
        if(add.empty()) break;
        for(long long k : add) banned_.insert(k);
        int nv=matchCore(ord);
        if(nv!=ub){ for(long long k : add) banned_.erase(k); break; }   /* 掉值就撤回，不静默接受 */
        vector<int> pd; int sd=assembleFrom(pd,ub);
        if(sd>bestSc){ bestSc=sd; bestP=pd; }
    }
    banned_.clear(); mO_=sO; mI_=sI;
    buildLeftIdx();
    zeroLossBreakCycles((int)M + 8);
    { vector<int> p1; int sc1=assembleFrom(p1,ub); if(sc1>bestSc){ bestSc=sc1; bestP=p1; } }
    for(int ban=0; ban<8; ban++){
        vector<vector<int>> cyc; collectCycles(cyc);
        if(cyc.empty()) break;
        vector<long long> ks;
        /* 逐环单独试（更细的粒度，累积禁边）：一次只禁一个环的最便宜边 */
        for(size_t c=0;c<cyc.size();c++){
            if(cyc[c].empty()) continue;
            int x=cyc[c][0]; if(mO_[x]<0) continue;
            ks.push_back(banKey(x,mO_[x]));
            break;
        }
        if(ks.empty()) break;
        for(long long k : ks) banned_.insert(k);
        matchCore(ord);                        /* 独立候选：重解后整体重算得分 */
        vector<int> p2; int sc2=assembleFrom(p2,ub); if(sc2>bestSc){ bestSc=sc2; bestP=p2; }
    }
    mO_=sO; mI_=sI;                           /* cC：原始匹配 */
    { vector<int> p3; int sc3=assembleFrom(p3,ub); if(sc3>bestSc){ bestSc=sc3; bestP=p3; } }
    perm.swap(bestP);
    return bestSc;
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
