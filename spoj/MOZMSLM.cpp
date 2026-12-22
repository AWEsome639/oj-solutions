#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){char buf[2000005];if(scanf("%s",buf)!=1)break;long long cs=0,csm=0,cnt=0;for(char*c=buf;*c;c++){if(*c=='s'){cnt+=csm;cs++;}else if(*c=='m'){csm+=cs;}}printf("%lld\n",cnt);}return 0;}
