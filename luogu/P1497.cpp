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
int main(){int n,k,h;scanf("%d %d %d",&n,&k,&h);vector<int> c(h);int sumk=0;
 for(int i=0;i<h;i++){scanf("%d",&c[i]);sumk+=c[i];}
 if(k>n||sumk!=k){printf("0\n");return 0;}
 // P(n,k) 种放法（每行每列至多一个）：P(n,k)^2 / k!
 // 颜色分配：k! / ∏ c_i!
 // 合并得：答案 = P(n,k)^2 / ∏ c_i!
 __int128 ways=1;
 for(int i=0;i<k;i++)ways*=(n-i);      // P(n,k)
 __int128 ans=ways*ways;                // P(n,k)^2
 for(int i=0;i<h;i++){__int128 f=1;for(int j=2;j<=c[i];j++)f*=j;ans/=f;}
 char buf[64];int pos=63;buf[pos]=0;__int128 t=ans;
 if(t==0){printf("0\n");return 0;}
 while(t){buf[--pos]=(char)('0'+(int)(t%10));t/=10;}
 printf("%s\n",buf+pos);}
