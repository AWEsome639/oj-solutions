#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;set<pair<long long,long long>> st;int cnt=0;
 for(int i=0;i<M;i++){long long r,c;scanf("%lld %lld",&r,&c);bool fr=true;
   for(int dr=-1;dr<=1&&fr;dr++)for(int dc=-1;dc<=1;dc++){if(st.count({r+dr,c+dc})){fr=false;break;}}
   if(fr){st.insert({r,c});cnt++;}}
 printf("%d\n",cnt);return 0;}
