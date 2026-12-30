#include <cstdio>
int main(){long long a,b;scanf("%lld %lld",&a,&b);
bool ok=false;
if(a+b==9)ok=true;
if(a-b==9)ok=true;
if(a*b==9)ok=true;
if(b!=0 && a%b==0 && a/b==9)ok=true;
printf("%s\n",ok?"Nine":"Nein");return 0;}
