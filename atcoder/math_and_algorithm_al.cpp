#include <bits/stdc++.h>
int main(){int T,N;if(scanf("%d %d",&T,&N)!=2)return 0;std::vector<int> d((size_t)T+1,0);
for(int i=0;i<N;i++){int l,r;scanf("%d %d",&l,&r);d[l]++;d[r]--;}
int cur=0;for(int t=0;t<T;t++){cur+=d[t];printf("%d\n",cur);}return 0;}
