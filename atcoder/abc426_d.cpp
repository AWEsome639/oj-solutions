#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;scanf("%d",&T);while(T--){int N;string S;cin>>N>>S;int cnt[2]={0,0},best[2]={0,0};int run=0;
 for(int i=0;i<N;i++){int v=S[i]-'0';cnt[v]++;if(i>0&&S[i]==S[i-1])run++;else run=1;if(run>best[v])best[v]=run;}
 ll c0=cnt[1]+2LL*(cnt[0]-best[0]); ll c1=cnt[0]+2LL*(cnt[1]-best[1]); printf("%lld\n",min(c0,c1));}
 return 0;}
