// P8325 [COCI 2021/2022 #5] Dijamant：统计"钻石"（菱形边框全 '#'、内部全 '.'）
// 以某个 '#' 为顶点向上扩张半径 r：包围盒 (i..i+2r, j-r..j+r) 内 '#' 的个数恰为 4r 即合法
#include <bits/stdc++.h>
using namespace std;
int main(){ int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
  vector<string> g(n);
  for(auto &s:g) cin>>s;
  vector<vector<int>> pre(n+1, vector<int>(m+1,0));
  for(int i=0;i<n;i++) for(int j=0;j<m;j++)
    pre[i+1][j+1]=pre[i][j+1]+pre[i+1][j]-pre[i][j]+(g[i][j]=='#');
  auto rect=[&](int r1,int c1,int r2,int c2){
    return pre[r2+1][c2+1]-pre[r1][c2+1]-pre[r2+1][c1]+pre[r1][c1];
  };
  long long ans=0;
  for(int i=0;i<n;i++) for(int j=0;j<m;j++){
    if(g[i][j]!='#') continue;
    for(int r=1; ; r++){
      int r2=i+2*r, c1=j-r, c2=j+r;
      if(r2>=n || c1<0 || c2>=m) break;
      if(rect(i,c1,r2,c2) == 4*r) ans++;
      // 若包围盒里 '#' 已经多于 4r，继续扩大只可能更多，可提前退出
      else if(rect(i,c1,r2,c2) > 4*r) break;
    }
  }
  printf("%lld\n", ans);
  return 0; }
