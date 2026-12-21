#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;cin>>N>>Q;vector<int>cnt(N+1,0),b(Q);for(int i=0;i<Q;i++){int x;cin>>x;if(x>=1)b[i]=x;else{int best=1;for(int j=1;j<=N;j++)if(cnt[j]<cnt[best])best=j;b[i]=best;}cnt[b[i]]++;}for(int i=0;i<Q;i++)cout<<b[i]<<" \n"[i==Q-1];return 0;}
