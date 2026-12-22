#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>L(N);vector<long long>H(N);for(int i=0;i<N;i++){scanf("%lld %d",&H[i],&L[i]);}
 vector<long long> suf(N+1,0);for(int i=N-1;i>=0;i--)suf[i]=max(suf[i+1],H[i]);
 int Q;scanf("%d",&Q);string out;out.reserve((size_t)Q*12);
 for(int i=0;i<Q;i++){int T;scanf("%d",&T);int idx=(int)(upper_bound(L.begin(),L.end(),T)-L.begin());out+=to_string(suf[idx]);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
