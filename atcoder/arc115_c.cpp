#include <cstdio>
int main(){int n;scanf("%d",&n);for(int i=1;i<=n;i++){int c=0,t=i;while(t){c++;t>>=1;}printf("%d%c",c,i==n?'\n':' ');}return 0;}
