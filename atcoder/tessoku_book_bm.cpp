#include <bits/stdc++.h>
int cnt[100005],A[100005];
int main(){int N;if(scanf("%d",&N)!=1)return 0;
for(int i=2;i<=N;i++)scanf("%d",&A[i]);
for(int i=N;i>=2;i--)cnt[A[i]]+=cnt[i]+1;
for(int i=1;i<=N;i++)printf("%d%c",cnt[i],i==N?'\n':' ');return 0;}
