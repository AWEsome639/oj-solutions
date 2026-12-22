#include<cstdio>
int main(){int T;scanf("%d",&T);while(T--){long long n,k;scanf("%lld%lld",&n,&k);long long ans=1000000000,t=k;for(long long p=2;p*p<=t;p+=(p==2?1:2)){if(t%p==0){long long e=0;while(t%p==0)t/=p,e++;long long v=0,q=n;while(q)q/=p,v+=q;long long c=v/e;if(c<ans)ans=c;}}if(t>1){long long v=0,q=n;while(q)q/=t,v+=q;if(v<ans)ans=v;}printf("%lld\n",ans);}return 0;}
