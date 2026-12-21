#include <bits/stdc++.h>
using namespace std;
int main(){int N,D;scanf("%d %d",&N,&D);vector<int>A(N);int maxv=0;for(int i=0;i<N;i++){scanf("%d",&A[i]);maxv=max(maxv,A[i]);}
 if(D==0){unordered_set<int> s(A.begin(),A.end());printf("%d\n", N-(int)s.size());return 0;}
 vector<int> cnt(maxv+1,0);for(int x:A)cnt[x]++;
 long long keep=0;
 for(int r=0;r<D;r++){long long dp2=0,dp1=0;for(int v=r;v<=maxv;v+=D){long long cur=max(dp1,dp2+cnt[v]);dp2=dp1;dp1=cur;}keep+=dp1;}
 printf("%lld\n",(long long)N-keep);return 0;}
