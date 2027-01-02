#include <bits/stdc++.h>
using namespace std;
int main(){int N,M,K,T;if(scanf("%d %d %d %d",&N,&M,&K,&T)!=4)return 0;vector<int>pre(N+2,0);for(int i=0;i<M;i++){int b;scanf("%d",&b);pre[b]=1;}for(int i=1;i<=N;i++)pre[i]+=pre[i-1];string out;out.reserve(4*K);for(int i=0;i<K;i++){int l,r;scanf("%d %d",&l,&r);int c=pre[r]-pre[l-1];out+= (c>=T?"YES\n":"NO\n");}fputs(out.c_str(),stdout);return 0;}