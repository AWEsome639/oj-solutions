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
int main(){int n;scanf("%d",&n);
 long long sc[9]={0}; // 队伍得分：1..4 菠萝，5..8 蓝莓
 int lastT[9];for(int i=0;i<9;i++)lastT[i]=-1000;
 for(int i=0;i<n;i++){int t,a,b;scanf("%d %d %d",&t,&a,&b);
  int teamA=(a<=4)?0:1;
  sc[teamA]+=100;
  // 双喷：同一队员上一次命中在 [t-10, t-1] 内
  if(t-lastT[a]>=1&&t-lastT[a]<=10)sc[teamA]+=50;
  lastT[a]=t;}
 printf("%lld %lld\n",sc[0],sc[1]);}
