#include <cstdio>
int main(){int a,b,da=0,db=0;scanf("%d %d",&a,&b);while(a){da++;a/=10;}while(b){db++;b/=10;}printf("%d\n",da*db);}
