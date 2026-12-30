#include <cstdio>
#include <algorithm>
int a[100005],b[100005];
int main(){int A,B,M;scanf("%d %d %d",&A,&B,&M);int ma=1<<30,mb=1<<30;
for(int i=0;i<A;i++){scanf("%d",&a[i]);if(a[i]<ma)ma=a[i];}
for(int i=0;i<B;i++){scanf("%d",&b[i]);if(b[i]<mb)mb=b[i];}
long long ans=(long long)ma+mb;
for(int i=0;i<M;i++){int x,y,c;scanf("%d %d %d",&x,&y,&c);long long v=(long long)a[x-1]+b[y-1]-c;if(v<ans)ans=v;}
printf("%lld\n",ans);}
