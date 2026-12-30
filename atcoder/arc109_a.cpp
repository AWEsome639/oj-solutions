#include <cstdio>
#include <algorithm>
#include <cstdlib>
using namespace std;
int main(){long long a,b,x,y;if(scanf("%lld %lld %lld %lld",&a,&b,&x,&y)!=4)return 0;long long step=min(y,2*x);long long best=1LL<<60;
 long long L[2]={a,a-1};for(int i=0;i<2;i++){long long L0=L[i];if(L0<1||L0>100)continue;best=min(best, x+llabs(b-L0)*step);}printf("%lld\n",best);return 0;}
