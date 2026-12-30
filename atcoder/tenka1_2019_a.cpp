#include <cstdio>
int main(){int a,b,c;scanf("%d %d %d",&a,&b,&c);
int lo=a<b?a:b, hi=a<b?b:a;printf("%s\n",(c>lo&&c<hi)?"Yes":"No");}
