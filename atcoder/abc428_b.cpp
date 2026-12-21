#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;string S;cin>>N>>K>>S;map<string,int> mp;for(int i=0;i+K<=N;i++)mp[S.substr(i,K)]++;int x=0;for(auto&p:mp)x=max(x,p.second);
 printf("%d\n",x);bool f=true;for(auto&p:mp)if(p.second==x){if(!f)printf(" ");printf("%s",p.first.c_str());f=false;}printf("\n");return 0;}
