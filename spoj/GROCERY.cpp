#include<cstdio>
int main(){int M=1e6,a,b,c;for(a=1;a<126;a++)for(b=a;b<593;b++)for(c=b;c<885;c++){int p=M*(a+b+c),q=a*b*c-M;if(q&&p%q==0){int d=p/q;if(c<=d&&a+b+c+d<=2000)printf("%d.%02d %d.%02d %d.%02d %d.%02d\n",a/100,a%100,b/100,b%100,c/100,c%100,d/100,d%100);}}}
