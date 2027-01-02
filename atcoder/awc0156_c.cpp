#include <bits/stdc++.h>
using namespace std;
int main(){int N,K; if(scanf("%d %d",&N,&K)!=2)return 0;
 vector<long long> A(N); for(int i=0;i<N;i++) scanf("%lld",&A[i]);
 sort(A.begin(),A.end());
 vector<long long> g; long long tot=0;
 for(int i=0;i+1<N;i++){ long long d=A[i+1]-A[i]; g.push_back(d); tot+=d; }
 sort(g.begin(),g.end(),greater<long long>());
 for(int i=0;i<K-1 && i<(int)g.size();i++) tot-=g[i];
 printf("%lld\n",tot); return 0;}
