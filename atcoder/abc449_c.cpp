#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,L,R;if(scanf("%d %d %d",&N,&L,&R)!=3)return 0;string S;cin>>S;vector<vector<int>> pos(26);
 for(int i=1;i<=N;i++)pos[S[i-1]-'a'].push_back(i);
 ll ans=0;
 for(int c=0;c<26;c++){vector<int>&v=pos[c];int sz=v.size();int a=0,b=0;
   for(int t=0;t<sz;t++){
     while(a<t&&v[t]-v[a]>R)a++;
     while(b<t&&v[t]-v[b]>=L)b++;
     if(b>a)ans+=(b-a);
   }
 }
 printf("%lld\n",ans);return 0;}
