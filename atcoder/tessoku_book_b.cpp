#include <cstdio>
int main(){int n,x,a[105];scanf("%d %d",&n,&x);int ok=0;for(int i=0;i<n;i++){scanf("%d",&a[i]);if(a[i]==x)ok=1;}printf(ok?"Yes\n":"No\n");return 0;}
