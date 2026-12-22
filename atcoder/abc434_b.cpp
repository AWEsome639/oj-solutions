#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<long long>sum(M+1,0);vector<int>cnt(M+1,0);for(int i=0;i<N;i++){int a,b;scanf("%d %d",&a,&b);sum[a]+=b;cnt[a]++;}for(int k=1;k<=M;k++)printf("%.12f\n",(double)sum[k]/cnt[k]);return 0;}
