// P1665 正方形计数：枚举每对点作为对角线，计算另外两个顶点，若都存在则计数；最后 /4
#include <bits/stdc++.h>
using namespace std;
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
  vector<long long> x(n), y(n);
  set<pair<long long,long long>> pts;
  for(int i=0;i<n;i++){ scanf("%lld %lld",&x[i],&y[i]); pts.insert({x[i],y[i]}); }
  long long cnt=0;
  for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){
    long long cx2=x[i]+x[j], cy2=y[i]+y[j];
    long long dx=y[i]-y[j], dy=x[j]-x[i];
    long long ax2=cx2+dx, ay2=cy2+dy;
    long long bx2=cx2-dx, by2=cy2-dy;
    if((ax2&1)||(ay2&1)||(bx2&1)||(by2&1)) continue;
    if(pts.count({ax2/2,ay2/2}) && pts.count({bx2/2,by2/2})) cnt++;
  }
  printf("%lld\n", cnt/2);
  return 0; }
