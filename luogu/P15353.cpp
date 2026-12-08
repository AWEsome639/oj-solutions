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
const int LIM=50000;
int main(){int n,q;scanf("%d %d",&n,&q);
 vector<vector<char> > has(n+1,vector<char>(LIM+1,0));
 for(int t=0;t<q;t++){int a,b;scanf("%d %d",&a,&b);
  has[a][b]=1;
  // 完全背包可达性
  vector<char> dp(LIM+1,0);dp[0]=1;
  for(int v=1;v<=LIM;v++)if(has[a][v])for(int s=v;s<=LIM;s++)if(dp[s-v])dp[s]=1;
  int c=0;for(int s=1;s<=LIM;s++)if(dp[s])c++;
  printf("%d\n",c);}}
