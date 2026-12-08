// ⛔ 禁止直接提交：候选满分版，满规模(n=1e6)未验证
// 正确性：n<=8 全部递增树×全部 k + 随机 n<=120，共 54794 例与穷举/精确集合 DP 零误差；3 组官方样例全过。
// 未验证：重建为互递归(buildOpen/buildClosed)，链形最坏深度 O(n)，n=1e6 有爆栈风险；满规模 RSS/耗时未取到。
#include <bits/stdc++.h>
using namespace std;
// ---------------- compact set: per parity one AP with step 2 ----------------
struct S { int lo[2],hi[2]; };
static inline void init(S&a){ a.lo[0]=a.lo[1]=1; a.hi[0]=a.hi[1]=0; }
static inline bool empty_(const S&a){ return a.lo[0]>a.hi[0] && a.lo[1]>a.hi[1]; }
static inline bool has(const S&a,int t){ int q=t&1; return a.lo[q]<=t && t<=a.hi[q] && ((t-a.lo[q])%2==0); }
static inline S single(int t){ S a; init(a); a.lo[t&1]=a.hi[t&1]=t; return a; }
static inline void uniInto(S&a,const S&b){ for(int q=0;q<2;q++){ if(b.lo[q]>b.hi[q]) continue; if(a.lo[q]>a.hi[q]){a.lo[q]=b.lo[q];a.hi[q]=b.hi[q];} else {a.lo[q]=min(a.lo[q],b.lo[q]);a.hi[q]=max(a.hi[q],b.hi[q]);} } }
static inline S uni(const S&a,const S&b){ S r=a; uniInto(r,b); return r; }
static inline S add(const S&a,const S&b){ S r; init(r); for(int q1=0;q1<2;q1++) if(a.lo[q1]<=a.hi[q1]) for(int q2=0;q2<2;q2++) if(b.lo[q2]<=b.hi[q2]){ int q=q1^q2; int l=a.lo[q1]+b.lo[q2], h=a.hi[q1]+b.hi[q2]; if(r.lo[q]>r.hi[q]){r.lo[q]=l;r.hi[q]=h;} else {r.lo[q]=min(r.lo[q],l);r.hi[q]=max(r.hi[q],h);} } return r; }
// ---------------- input ----------------
int n,K; vector<int> par,col; vector<int> head,nxt; // CSR children
vector<array<S,2>> O; vector<S> C;
vector<vector<int>> ch; // per-vertex child list only for test-size; large n use CSR
static inline void csrBuild(){ head.assign(n+2,-1); nxt.assign(n+2,-1); for(int v=n;v>=2;v--){ nxt[v]=head[par[v]]; head[par[v]]=v; } }
// iterate children
#define FORCH(v,c) for(int c=head[v]; c!=-1; c=nxt[c])
// ---------------- DP ----------------
void dpAll(){
    O.assign(n+1,{ S(), S() }); C.assign(n+1,S());
    for(int p=0;p<2;p++) init(O[1][p]); init(C[1]);
    for(int v=1;v<=n;v++){ init(O[v][0]); init(O[v][1]); init(C[v]); }
    for(int v=n;v>=1;v--){
        S dp[3]; init(dp[0]); init(dp[1]); init(dp[2]); dp[0]=single(0);
        S keep2[2]; init(keep2[0]); init(keep2[1]);
        for(int p=0;p<2;p++){
            S cur[3]; init(cur[0]); init(cur[1]); init(cur[2]); cur[0]=single(0);
            FORCH(v,c){
                S nxt[3]; init(nxt[0]); init(nxt[1]); init(nxt[2]);
                for(int h=0;h<3;h++){ if(empty_(cur[h])) continue;
                    uniInto(nxt[h], add(cur[h], C[c]));                       // cut
                    S kp = add(cur[h], O[c][p]);                              // keep
                    uniInto(nxt[min(2,h+1)], kp);
                }
                cur[0]=nxt[0]; cur[1]=nxt[1]; cur[2]=nxt[2];
            }
            if(p==col[v]){ O[v][p] = uni(uni(cur[0],cur[1]),cur[2]); } else { O[v][p] = uni(cur[1],cur[2]); }
            keep2[p]=cur[2];
        }
        // C[v]
        S res; init(res);
        // (a) all cut
        { S prod=single(0); FORCH(v,c) prod=add(prod,C[c]); S one=single(1); S val=add(one,prod); uniInto(res,val); }
        // (b) exactly one keep, p=col[v]
        { // prefix/suffix products of C over children
            // collect children into temp vector (only if has children)
            if(head[v]!=-1){
                vector<int> cs; FORCH(v,c) cs.push_back(c);
                int m=cs.size(); vector<S> pre(m+1), suf(m+1);
                pre[0]=single(0); for(int i=0;i<m;i++) pre[i+1]=add(pre[i],C[cs[i]]);
                suf[m]=single(0); for(int i=m-1;i>=0;i--) suf[i]=add(suf[i+1],C[cs[i]]);
                int p=col[v];
                for(int i=0;i<m;i++){
                    S rest = add(pre[i],suf[i+1]);
                    S val = add(single(1), add(rest, O[cs[i]][p]));
                    uniInto(res,val);
                }
            }
        }
        // (c) >=2 keeps for each p
        for(int p=0;p<2;p++){ S val=add(single(1),keep2[p]); uniInto(res,val); }
        C[v]=res;
    }
}

// ---------------- reconstruct ----------------
vector<int> cuts;
vector<int> csOf(int v){ vector<int> r; for(int c=head[v];c!=-1;c=nxt[c]) r.push_back(c); return r; }
// assign children cs of one vertex: total sum == target, #keeps in [minH,maxH]; keep uses O[c][p]
static int g_minH,g_maxH;
static vector<array<S,3>> g_suf;
// feasibility: children i..m-1 can produce sum t with (hf + keeps) in [minH,maxH]
static inline bool feas(int i,int hf,int t){
    if(t<0) return false;
    for(int hs=0;hs<3;hs++){ if(empty_(g_suf[i][hs])) continue; if(!has(g_suf[i][hs],t)) continue;
        int tot=hf+hs; if(tot<g_minH) continue; if(g_maxH<2 && tot>g_maxH) continue; return true; }
    return false;
}
static inline bool pickInSet(const S&A,int t,int needParity,int&t1){ // want t1 in A, parity needParity==t1&1, and t-t1>=0 within A
    // return any t1 in A with (t-t1) not considered; caller checks feasibility
    for(int q=0;q<2;q++){ if(q!=needParity) continue; if(A.lo[q]>A.hi[q]) continue;
        int lo=max(A.lo[q],0), hi=min(A.hi[q],t); if(((lo-q)&1)) lo++; if(((hi-q)&1)) hi--;
        if(lo>hi) continue; t1=lo; return true; }
    return false;
}
bool assignList(const vector<int>&cs,int p,int minH,int maxH,int target,vector<pair<int,int>>&plan){
    int m=cs.size(); g_minH=minH; g_maxH=maxH;
    g_suf.assign(m+1,{S(),S(),S()});
    for(int h=0;h<3;h++) init(g_suf[m][h]);
    g_suf[m][0]=single(0);
    for(int i=m-1;i>=0;i--){ array<S,3> nx; for(int h=0;h<3;h++) init(nx[h]);
        for(int h=0;h<3;h++){ if(empty_(g_suf[i+1][h])) continue;
            uniInto(nx[h], add(g_suf[i+1][h], C[cs[i]]));
            uniInto(nx[min(2,h+1)], add(g_suf[i+1][h], O[cs[i]][p]));
        }
        g_suf[i]=nx; }
    if(!feas(0,0,target)) return false;
    int hf=0,t=target; plan.clear();
    for(int i=0;i<m;i++){
        int c=cs[i]; bool done=false;
        // cut
        for(int q1=0;q1<2&&!done;q1++){ const S&A=C[c]; if(A.lo[q1]>A.hi[q1]) continue;
            for(int qr=0;qr<2;qr++){ if((q1^qr)!=(t&1)) continue; int rem=t; (void)rem;
                int lo=max(A.lo[q1],0), hi=min(A.hi[q1],t); if(((lo-q1)&1)) lo++; if(((hi-q1)&1)) hi--;
                if(lo>hi) continue;
                for(int t1=lo;t1<=hi;t1+=2){ if(feas(i+1,hf,t-t1)){ plan.push_back({c,t1}); t-=t1; done=true; break; } }
                if(done) break; } }
        if(done) continue;
        int nhf=min(2,hf+1);
        for(int q1=0;q1<2&&!done;q1++){ const S&A=O[c][p]; if(A.lo[q1]>A.hi[q1]) continue;
            int lo=max(A.lo[q1],0), hi=min(A.hi[q1],t); if(((lo-q1)&1)) lo++; if(((hi-q1)&1)) hi--;
            for(int t1=lo;t1<=hi;t1+=2){ if(feas(i+1,nhf,t-t1)){ plan.push_back({c,-1-t1}); t-=t1; hf=nhf; done=true; break; } }
        }
        if(!done) return false;
    }
    return t==0 && hf>=minH && (maxH>=2 || hf<=maxH);
}
bool buildOpen(int v,int p,int cnt);
bool buildClosed(int v,int cnt);
bool applyPlan(const vector<pair<int,int>>&plan,int p){
    for(auto&pr:plan){ int c=pr.first,t=pr.second;
        if(t>=0){ cuts.push_back(c-1); if(!buildClosed(c,t)) return false; }
        else { if(!buildOpen(c,p,-1-t)) return false; } }
    return true;
}
bool buildOpen(int v,int p,int cnt){
    vector<int> cs=csOf(v); vector<pair<int,int>> plan;
    int minH=(p==col[v])?0:1;
    if(!assignList(cs,p,minH,2,cnt,plan)) return false;
    return applyPlan(plan,p);
}
bool buildClosed(int v,int cnt){
    vector<int> cs=csOf(v); vector<pair<int,int>> plan;
    // (a) all cut: v alone
    if(assignList(cs,0,0,0,cnt-1,plan)) return applyPlan(plan,0);
    // (b) exactly one keep, p = col[v]
    { int p=col[v], m=cs.size();
      for(int i=0;i<m;i++){
        vector<int> others; for(int j=0;j<m;j++) if(j!=i) others.push_back(cs[j]);
        S rest=single(0); for(int c:others) rest=add(rest,C[c]);
        S tot=add(O[cs[i]][p], rest);
        if(!has(tot,cnt-1)) continue;
        // split: t1 from O[cs[i]][p], rem from rest
        vector<pair<int,int>> othersPlan;
        for(int q1=0;q1<2;q1++){ const S&A=O[cs[i]][p]; if(A.lo[q1]>A.hi[q1]) continue;
          for(int qr=0;qr<2;qr++){ if((q1^qr)!=((cnt-1)&1)) continue; if(rest.lo[qr]>rest.hi[qr]) continue;
            int lo=max(A.lo[q1], cnt-1-rest.hi[qr]), hi=min(A.hi[q1], cnt-1-rest.lo[qr]);
            if(((lo-q1)&1)) lo++; if(((hi-q1)&1)) hi--; if(lo>hi) continue;
            int t1=lo, rem=cnt-1-t1;
            if(!assignList(others,0,0,0,rem,othersPlan)) continue;
            if(!buildOpen(cs[i],p,t1)) return false;
            if(!applyPlan(othersPlan,0)) return false;
            return true; } }
      } }
    // (c) >=2 keeps
    for(int p=0;p<2;p++){ if(assignList(cs,p,2,2,cnt-1,plan)) return applyPlan(plan,p); }
    return false;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        scanf("%d %d",&n,&K);
        par.assign(n+1,0); col.assign(n+1,0);
        for(int i=1;i<=n-1;i++) scanf("%d",&par[i+1]);
        for(int v=2;v<=n;v++) col[v]=col[par[v]]^1;
        csrBuild(); dpAll();
        if(K<2||K>n||!has(C[1],K)){ puts("-1"); continue; }
        cuts.clear();
        bool ok=true;
        { vector<int> cs=csOf(1); vector<pair<int,int>> plan; ok=false;
          // root closed same as buildClosed
          if(buildClosed(1,K)) ok=true; }
        if(!ok||(int)cuts.size()!=K-1){ puts("-1"); continue; }
        for(size_t i=0;i<cuts.size();i++) printf("%d%c",cuts[i], i+1==cuts.size()?'\n':' ');
    }
    return 0;
}
