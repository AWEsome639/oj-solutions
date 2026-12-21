#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<long long> B(N),W(M);for(auto&x:B)scanf("%lld",&x);for(auto&x:W)scanf("%lld",&x);sort(B.rbegin(),B.rend());sort(W.rbegin(),W.rend());vector<long long> pB(N+1,0),pW(M+1,0);for(int i=0;i<N;i++)pB[i+1]=pB[i]+B[i];for(int i=0;i<M;i++)pW[i+1]=pW[i]+W[i];vector<long long> suf(N+1);suf[N]=pB[N];for(int i=N-1;i>=0;i--)suf[i]=max(pB[i],suf[i+1]);long long ans=LLONG_MIN;for(int k=0;k<=M&&k<=N;k++)ans=max(ans,pW[k]+suf[k]);printf("%lld\n",ans);return 0;}
