#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <algorithm>
using namespace std;
static long long gcdll(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int n;static long long h[100005];static int f[100005];
int main(){scanf("%d",&n);for(int i=1;i<=n;i++)scanf("%lld",&h[i]);
 for(int l=1;l<=n;l++){
  long long g=0;
  for(int r=l;r<=n;r++){
   g=gcdll(g,h[r]);
   int len=r-l+1;
   // 区间内所有 h[i]==g 的位置都能取这个长度
   for(int i=l;i<=r;i++)if(h[i]==g&&len>f[i])f[i]=len;
   if(g==1&&len>1&&r-l+1<=n){} // 剪枝不做，保持简单
  }}
 for(int i=1;i<=n;i++)printf("%d%c",f[i],(i==n)?'\n':' ');}
