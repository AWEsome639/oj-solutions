#include <cstdio>
int main(){int n;scanf("%d",&n);long long v=0;for(int i=0;i<n;i++){char t[4];long long a;scanf("%s %lld",t,&a);if(t[0]=='+')v+=a;else if(t[0]=='-')v-=a;else v*=a;v%=10000;if(v<0)v+=10000;printf("%lld\n",v);}return 0;}
