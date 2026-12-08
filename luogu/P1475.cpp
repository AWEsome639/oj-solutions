// P1475 [USACO2.3] 控制公司 Controlling Companies
// 对每个公司 h 做闭包：统计 h 通过已控制公司间接持有的股份，>50% 即控制，直到不再扩张
#include <bits/stdc++.h>
using namespace std;
int main(){ int N; if(scanf("%d",&N)!=1) return 0;
  vector<array<int,3>> edges;
  int maxId=0;
  for(int i=0;i<N;i++){ int a,b,p; scanf("%d %d %d",&a,&b,&p);
    edges.push_back({a,b,p}); maxId=max({maxId,a,b}); }
  int n=maxId;
  vector<vector<int>> own(n+1, vector<int>(n+1,0));
  for(auto &e:edges) own[e[0]][e[1]] += e[2];
  vector<pair<int,int>> ans;
  for(int h=1;h<=n;h++){
    vector<char> ctrl(n+1,0);
    vector<int> cnt(n+1,0);
    ctrl[h]=1;
    bool changed=true;
    while(changed){
      changed=false;
      fill(cnt.begin(), cnt.end(), 0);
      for(int c=1;c<=n;c++) if(ctrl[c])
        for(int j=1;j<=n;j++) cnt[j]+=own[c][j];
      for(int j=1;j<=n;j++) if(!ctrl[j] && cnt[j]>50){ ctrl[j]=1; changed=true; }
    }
    for(int j=1;j<=n;j++) if(j!=h && ctrl[j]) ans.push_back({h,j});
  }
  sort(ans.begin(), ans.end());
  for(auto &p:ans) printf("%d %d\n", p.first, p.second);
  return 0; }
