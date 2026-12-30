#include <cstdio>
typedef long long ll;
int main(){int T;scanf("%d",&T);while(T--){ll x[3];for(int i=0;i<3;i++)scanf("%lld",&x[i]);ll s=x[0]+x[1]+x[2];bool ok=(s%3==0);ll m3=s/3;if(ok)for(int i=0;i<3;i++)if(((m3-x[i])%2+2)%2!=0)ok=false;if(!ok){printf("-1\n");continue;}ll t1=0,low=0;for(int i=0;i<3;i++){ll d=m3-x[i];if(d<0)d=-d;if((d+1)/2>t1)t1=(d+1)/2;if(m3-x[i]>0)low+=(m3-x[i])/2;}if(low>t1)t1=low;ll lo=0,hi=0;for(int i=0;i<3;i++){ll y=m3+2*t1-x[i];if(y<0){lo=1e18;}else{ll a=y/2-t1;if(a>0)lo+=a;hi+=y/4;}}if(!(lo<=t1&&t1<=hi)){printf("-1\n");continue;}printf("%lld\n",t1);}return 0;}
