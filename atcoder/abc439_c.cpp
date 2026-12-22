#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<unsigned char> cnt(N+1,0);
 for(long long x=1; x*x+(x+1)*(x+1)<=N; x++){
   for(long long y=x+1; x*x+y*y<=N; y++){int v=(int)(x*x+y*y);if(cnt[v]<2)cnt[v]++;}
 }
 vector<int> res;for(int n=1;n<=N;n++)if(cnt[n]==1)res.push_back(n);
 printf("%d\n",(int)res.size());
 for(size_t i=0;i<res.size();i++)printf("%d%c",res[i],i+1==res.size()?'\n':' ');
 if(res.empty())printf("\n");
 return 0;}
