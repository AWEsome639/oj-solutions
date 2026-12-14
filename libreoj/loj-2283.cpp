#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// USACO 2018.12 Platinum Sort It Out.
// Minimal shouting set = complement of a longest increasing subsequence (LIS).
// K-th lexicographically smallest complement corresponds to K-th largest LIS
// (by label sequence). Count suffix LIS completions with a Fenwick tree and
// reconstruct level by level. Grouping indices by LIS level avoids the old
// O(N * #levels) rescan of the whole array (which was O(N^2)).
struct FenwickMax {
    int n; vector<int> t;
    FenwickMax(int n=0):n(n),t(n+2,0){}
    void update(int i,int v){ for(;i<=n;i+=i&-i) if(t[i]<v)t[i]=v; }
    int query(int i){ int r=0; for(;i>0;i-=i&-i) if(t[i]>r)r=t[i]; return r; }
};
struct FenwickSum {
    int n; ll cap; vector<ll> t;
    FenwickSum(int n=0,ll cap=0):n(n),cap(cap),t(n+2,0){}
    void add(int i,ll v){ for(;i<=n;i+=i&-i){ ll x=t[i]+v; if(x>cap||x<t[i]) x=cap; t[i]=x; } }
    ll query(int i){ ll r=0; for(;i>0;i-=i&-i){ r+=t[i]; if(r>cap) r=cap; } return r; }
};
int main(){
    int N; ll K;
    if(!(cin>>N>>K)) return 0;
    vector<int> a(N+1);
    for(int i=1;i<=N;i++) cin>>a[i];
    vector<int> lis(N+1,0);
    int best=0;
    {
        FenwickMax fm(N);
        for(int i=N;i>=1;i--){
            // longest increasing subsequence starting at i, values > a[i]
            int rev=N-a[i]+1; // values > a[i] map to reversed indices < rev
            lis[i]=1+fm.query(rev-1);
            fm.update(rev,lis[i]);
            if(lis[i]>best) best=lis[i];
        }
    }
    vector<vector<int>> byLevel(best+1);
    for(int i=1;i<=N;i++) byLevel[lis[i]].push_back(i);
    for(int L=1;L<=best;L++)
        sort(byLevel[L].begin(),byLevel[L].end(),[&](int x,int y){ return a[x]>a[y]; });
    ll cap=K+1;
    vector<ll> dp(N+1,0);
    // dp[i] = number of LIS completions (as increasing-position/value suffix)
    // starting with i as current element, capped at K+1.
    for(int i=1;i<=N;i++) if(lis[i]==1) dp[i]=1;
    for(int L=2;L<=best;L++){
        FenwickSum fs(N,cap);
        for(int i=N;i>=1;i--){
            if(lis[i]==L-1) fs.add(N-a[i]+1,dp[i]);
            else if(lis[i]==L) dp[i]=fs.query(N-a[i]);
        }
    }
    vector<char> kept(N+1,1); // 1 = in S (shouted), 0 = in U (LIS element)
    int prevPos=0, prevLabel=0;
    ll rem=K;
    for(int L=best;L>=1;L--){
        for(int idx : byLevel[L]){
            if(idx<=prevPos || a[idx]<=prevLabel) continue;
            if(dp[idx]<rem){ rem-=dp[idx]; }
            else { prevPos=idx; prevLabel=a[idx]; kept[a[idx]]=0; break; }
        }
    }
    vector<int> ans;
    for(int i=1;i<=N;i++) if(kept[i]) ans.push_back(i);
    printf("%d\n",(int)ans.size());
    for(int x:ans) printf("%d\n",x);
    return 0;
}
