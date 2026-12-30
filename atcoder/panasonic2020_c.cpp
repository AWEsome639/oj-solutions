#include <cstdio>
typedef long long ll;
int main(){ll a,b,c;scanf("%lld%lld%lld",&a,&b,&c);if(c<=a+b){printf("No\n");return 0;}__int128 d=(__int128)c-a-b;if(d*d>4*(__int128)a*b)printf("Yes\n");else printf("No\n");return 0;}
