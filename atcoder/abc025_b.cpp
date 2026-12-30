#include <cstdio>
#include <cstring>
int main(){int n,a,b;if(scanf("%d %d %d",&n,&a,&b)!=3)return 0;long long pos=0;
 for(int i=0;i<n;i++){char s[16];long long d;scanf("%s %lld",s,&d);
  long long m=d<a?a:(d>b?b:d);
  if(!strcmp(s,"East"))pos+=m;else pos-=m;}
 if(pos>0)printf("East %lld\n",pos);else if(pos<0)printf("West %lld\n",-pos);else printf("0\n");
 return 0;}
