#include <cstdio>
#include <vector>
int main(){int n,q;if(scanf("%d %d",&n,&q)!=2)return 0;
std::vector<int> d(n+1,0);
for(int i=0;i<q;i++){int l,r;scanf("%d %d",&l,&r);d[l-1]^=1;d[r]^=1;}
int cur=0;for(int i=0;i<n;i++){cur^=d[i];putchar(cur?'1':'0');}
putchar('\n');return 0;}
