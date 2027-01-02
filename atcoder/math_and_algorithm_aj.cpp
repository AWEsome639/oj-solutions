
#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<long long> d(N+2,0);
for(int i=0;i<Q;i++){int L,R;long long X;scanf("%d %d %lld",&L,&R,&X);d[L]+=X;d[R+1]-=X;}
vector<long long> h(N+1,0);long long cur=0;
for(int i=1;i<=N;i++){cur+=d[i];h[i]=cur;}
string s;for(int i=1;i<N;i++){s+= h[i]>h[i+1]?'>':(h[i]==h[i+1]?'=':'<');}
printf("%s\n",s.c_str());return 0;}
