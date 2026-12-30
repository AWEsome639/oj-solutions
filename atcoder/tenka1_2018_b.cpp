#include <cstdio>
int main(){long long a,b;int k;scanf("%lld %lld %d",&a,&b,&k);
for(int i=0;i<k;i++){long long *cur=(i%2==0)?&a:&b;long long *oth=(i%2==0)?&b:&a;
if(*cur%2==1)(*cur)--;long long half=*cur/2;*cur-=half;*oth+=half;}
printf("%lld %lld\n",a,b);}
