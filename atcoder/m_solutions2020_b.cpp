#include <cstdio>
int main(){long long a,b,c;int k;
 if(scanf("%lld %lld %lld %d",&a,&b,&c,&k)!=4) return 0;
 int kb=0;long long bb=b;
 while(bb<=a&&kb<=k){bb*=2;kb++;}
 int kc=0;long long cc=c;
 while(cc<=bb&&kc<=k){cc*=2;kc++;}
 printf(bb>a&&cc>bb&&kb+kc<=k?"Yes\n":"No\n");}
