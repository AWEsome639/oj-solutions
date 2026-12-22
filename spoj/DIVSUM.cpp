#include <bits/stdc++.h>
using namespace std;
static int s[500005];
int main(){for(int i=1;i<=250000;i++)for(int j=i+i;j<=500000;j+=i)s[j]+=i;int T;if(scanf("%d",&T)!=1)return 0;char buf[1<<20];size_t bl=0;while(T--){int n;if(scanf("%d",&n)!=1)break;bl+=sprintf(buf+bl,"%d\n",s[n]);if(bl>(1<<20)-64){fwrite(buf,1,bl,stdout);bl=0;}}if(bl)fwrite(buf,1,bl,stdout);return 0;}
