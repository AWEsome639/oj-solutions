#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    vector<int> to(n+1); vector<long long> w(n+1,0);
    vector<int> indeg(n+1,0);
    for(int i=1;i<=n;i++){ int p; long long L; scanf("%d %lld",&p,&L); to[i]=p; w[i]=L; indeg[p]++; }
    vector<vector<int>> rev(n+1);
    for(int i=1;i<=n;i++) rev[to[i]].push_back(i);
    vector<long long> b1(n+1,0), b2(n+1,0), bd(n+1,0);
    auto upd=[&](int p,long long v){
        if(v>=b1[p]){ b2[p]=b1[p]; b1[p]=v; }
        else if(v>b2[p]) b2[p]=v;
    };
    // peel
    vector<int> st; st.reserve(n);
    for(int i=1;i<=n;i++) if(indeg[i]==0) st.push_back(i);
    vector<char> removed(n+1,0);
    vector<int> order; order.reserve(n);
    size_t head=0;
    while(head<st.size()){
        int v=st[head++];
        removed[v]=1; order.push_back(v);
        // v's aggregates already final: its children processed earlier
        long long dv=max(bd[v], b1[v]+b2[v]); // diameter inside v's subtree (not used upward except for bd)
        int p=to[v];
        bd[p]=max(bd[p], dv);
        upd(p, b1[v]+w[v]);
        indeg[p]--;
        if(indeg[p]==0) st.push_back(p);
    }
    vector<char> oncyc(n+1,0);
    for(int i=1;i<=n;i++) if(!removed[i]) oncyc[i]=1;
    vector<char> seen(n+1,0);
    unsigned long long ans=0;
    for(int s=1;s<=n;s++){
        if(!oncyc[s]||seen[s]) continue;
        vector<int> cyc;
        int cur=s;
        do{ cyc.push_back(cur); seen[cur]=1; cur=to[cur]; } while(cur!=s);
        int k=(int)cyc.size();
        long long best=0;
        for(int i=0;i<k;i++){ best=max(best, max(bd[cyc[i]], b1[cyc[i]]+b2[cyc[i]])); }
        // cycle crossing
        if(k>=2){
            vector<long long> pr(2*k+1,0);
            for(int i=0;i<2*k;i++) pr[i+1]=pr[i]+w[cyc[i%k]];
            // deque of indices with max (b1 - pr)
            deque<int> dq;
            for(int j=1;j<=2*k-1;j++){
                int iadd=j-1;
                long long val=b1[cyc[iadd%k]]-pr[iadd];
                while(!dq.empty() && (b1[cyc[dq.back()%k]]-pr[dq.back()])<=val) dq.pop_back();
                dq.push_back(iadd);
                while(!dq.empty() && dq.front()<j-k+1) dq.pop_front();
                if(!dq.empty()){
                    long long cand=b1[cyc[j%k]]+pr[j]+(b1[cyc[dq.front()%k]]-pr[dq.front()]);
                    best=max(best,cand);
                }
            }
        }
        ans+=(unsigned long long)best;
    }
    printf("%llu\n",ans);
    return 0;
}
