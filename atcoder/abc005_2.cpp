#include <cstdio>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;int best=1<<30;for(int i=0;i<n;i++){int t;scanf("%d",&t);best=std::min(best,t);}printf("%d\n",best);return 0;}
