#include<cstdio>
using U=long;using I=__int128;
#define O(x) printf("%ld\n",x)
I p[120]={0,1,1};
int P(U n){if(n<4)return 1;U d=n-1,r=1,a=2;for(;d;d/=2,a=(I)a*a%n)if(d&1)r=(I)r*a%n;return r==1;}
main(){int T,n;scanf("%d",&T);I a=1,b=1;for(int n=3;n<119;n++){I c=a+b;a=b;b=c;p[n]=c;for(int d=1;d<n;d++)if(n%d==0)p[n]/=p[d];}while(T--){scanf("%d",&n);int z[]={6,-1,12,-1,97,193,101,743519377,103,519121,107,1247833,109,827728777,113,677},a=0;for(int i=0;i<16;i+=2)if(z[i]==n)a=z[i+1];if(a<0){puts("IMPOSSIBLE");continue;}if(a){printf("%d\n",a);continue;}U x=p[n];if(P(x)){O(x);continue;}for(U d=2;;d++)if(x%d==0){while(x%d==0)x/=d;if(n%d){O(d);break;}}}}
