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
int H,T,n;static int dp[505][505];
int main(){scanf("%d %d",&H,&T);scanf("%d",&n);
 for(int i=0;i<n;i++){int h,t,k;scanf("%d %d %d",&h,&t,&k);
  for(int a=H;a>=h;a--)for(int b=T;b>=t;b--)
   if(dp[a-h][b-t]+k>dp[a][b])dp[a][b]=dp[a-h][b-t]+k;}
 printf("%d\n",dp[H][T]);}
