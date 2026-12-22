#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int>d(M+1,0);for(int i=0;i<N;i++){int a,b;scanf("%d %d",&a,&b);d[a]--;d[b]++;}for(int j=1;j<=M;j++)printf("%d\n",d[j]);return 0;}
