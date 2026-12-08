// P1612 [yLOI2018] 树上的链：对每个 u，沿父链向上能取到的最长链（点权和 <= c_u）
// 做法：DFS 维护当前根到节点的路径与从 u 往上累积的点权和（前缀和数组 + 二分）
#include <bits/stdc++.h>
using namespace std;
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
  vector<vector<int>> ch(n+1);
  vector<int> par(n+1,0);
  for(int i=2;i<=n;i++){ scanf("%d",&par[i]); ch[par[i]].push_back(i); }
  vector<long long> w(n+1), c(n+1);
  for(int i=1;i<=n;i++) scanf("%lld",&w[i]);
  for(int i=1;i<=n;i++) scanf("%lld",&c[i]);
  // 迭代 DFS：path = 从根到当前节点的节点序列；acc = 从当前节点往上到 path[k] 的点权和
  vector<int> path;
  vector<long long> acc;   // acc[k] = sum(w[path[k..path.size()-1]])
  vector<int> ans(n+1,0);
  // 栈元素: (节点, 状态 0=进入 1=退出)
  vector<pair<int,int>> st; st.push_back({1,0});
  while(!st.empty()){
    auto [u,state]=st.back(); st.pop_back();
    if(state==0){
      path.push_back(u);
      acc.push_back(w[u] + (acc.empty()? 0LL : acc.back()));
      // 在 acc 上二分：找最小的 k 使 acc[k] - (k+1<acc.size()? acc.back():0) hmm
      // 直接二分：从 u 往上累积的和 = acc.back() - (k>0 ? acc[k-1] : 0)，要求 <= c[u]
      long long total = acc.back();
      int lo=0, hi=(int)acc.size()-1, best=hi;
      while(lo<=hi){
        int mid=(lo+hi)/2;
        long long sum = total - (mid>0? acc[mid-1] : 0);
        if(sum <= c[u]){ best=mid; hi=mid-1; }
        else lo=mid+1;
      }
      ans[u] = (int)acc.size() - best;
      st.push_back({u,1});
      for(auto it=ch[u].rbegin(); it!=ch[u].rend(); ++it) st.push_back({*it,0});
    } else {
      path.pop_back(); acc.pop_back();
    }
  }
  for(int i=1;i<=n;i++) printf("%d%c", ans[i], i<n?' ':'\n');
  return 0; }
