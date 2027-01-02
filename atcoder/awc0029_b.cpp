#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<long long>w(N+1);for(int i=1;i<=N;i++)scanf("%lld",&w[i]);string out;for(int i=0;i<Q;i++){int t;scanf("%d",&t);if(t==1){int a,b;scanf("%d %d",&a,&b);w[b]+=w[a];w[a]=0;}else{int c;scanf("%d",&c);out+=to_string(w[c])+"\n";}}fputs(out.c_str(),stdout);return 0;}