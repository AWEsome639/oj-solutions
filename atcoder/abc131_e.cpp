#include <bits/stdc++.h>
using namespace std;
int main(){int n;long long k;if(scanf("%d %lld",&n,&k)!=2)return 0;
 long long base=(long long)(n-1)*(n-2)/2;
 if(k>base){printf("-1\n");return 0;}
 long long extra=base-k;
 vector<pair<int,int>>e;
 for(int i=2;i<=n;i++)e.push_back({1,i});
 int a=2,b=3;
 while(extra>0){e.push_back({a,b});extra--;
  b++;if(b>n){a++;b=a+1;}}
 printf("%d\n",(int)e.size());
 for(auto&p:e)printf("%d %d\n",p.first,p.second);
 return 0;}
