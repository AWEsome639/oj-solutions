// P1504 积木城堡：每座城堡可去掉若干积木（保持顺序），求所有城堡都能达到的最大公共高度
// 每座城堡的可能高度 = 其积木的 0/1 背包可达和（bitset）；答案 = 所有 bitset 的按位与中最高位
#include <bits/stdc++.h>
using namespace std;
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
  const int MAXH=10005;
  vector<bitset<10005>> acc(n);
  for(int i=0;i<n;i++){
    acc[i].reset(); acc[i].set(0);
    int v;
    while(scanf("%d",&v)==1 && v!=-1){
      if(v<0) break;
      acc[i] |= (acc[i] << v);
    }
  }
  bitset<10005> common = acc[0];
  for(int i=1;i<n;i++) common &= acc[i];
  int ans=0;
  for(int h=MAXH-1;h>=1;h--) if(common.test(h)){ ans=h; break; }
  printf("%d\n", ans);
  return 0; }
