#include <cstdio>
typedef long long ll;
int main(){ll X;scanf("%lld",&X);for(ll A=-200;A<=200;A++){for(ll B=-200;B<=200;B++){ll a5=A*A*A*A*A,b5=B*B*B*B*B;if(a5-b5==X){printf("%lld %lld\n",A,B);return 0;}}}return 0;}
