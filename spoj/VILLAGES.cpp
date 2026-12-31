#include <bits/stdc++.h>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
 int W=(n+63)/64; std::vector<std::vector<unsigned long long> > a(n,std::vector<unsigned long long>(W,0));
 for(int i=0;i<m;i++){int l,r;scanf("%d %d",&l,&r);l--;r--;a[l][r>>6]|=1ULL<<(r&63);}
 long long ans=0;
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
   long long c=0;
   for(int w=0;w<W;w++)c+=__builtin_popcountll(a[i][w]&a[j][w]);
   ans+=c*(c-1)/2;}
 printf("%lld\n",ans);return 0;}
