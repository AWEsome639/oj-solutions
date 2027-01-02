#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;long long ans=0,cur=0;for(int i=0;i<N;i++){int s;scanf("%d",&s);if(s==1){cur++;if(cur==K)ans++;}else cur=0;}printf("%lld\n",ans);return 0;}