#include <cstdio>
#include <algorithm>
int main(){int a[4];for(int i=0;i<4;i++) if(scanf("%d",&a[i])!=1) return 0;
 std::sort(a,a+4);
 int t[4]={1,4,7,9};
 bool ok=true;for(int i=0;i<4;i++) if(a[i]!=t[i]) ok=false;
 printf(ok?"YES\n":"NO\n");}
