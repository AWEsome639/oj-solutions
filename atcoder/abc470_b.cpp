#include <cstdio>
int main(){int n;scanf("%d",&n);int f[128]={0};for(int i=0;i<n;i++){int c;scanf("%d",&c);f[c]++;}
int mx=0;for(int i=1;i<=n;i++)if(f[i]>mx)mx=f[i];printf("%d\n",n-mx);return 0;}
