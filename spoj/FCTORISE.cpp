#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;if(scanf("%d",&n)!=1)return 0;while(n--){ll m;if(scanf("%lld",&m)!=1)break;ll y=0,x=0;for(;;y++){ll s=m+y*y;x=(ll)sqrtl((long double)s);while((x+1)*(x+1)<=s)x++;while(x*x>s)x--;if(x*x==s)break;}printf("%lld = %lld^2 - %lld^2 = %lld*%lld\n",m,x,y,x+y,x-y);}return 0;}
