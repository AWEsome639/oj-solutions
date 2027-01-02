#include <bits/stdc++.h>
using namespace std;
int main(){long long a,b,c;if(scanf("%lld %lld %lld",&a,&b,&c)!=3)return 0;
 __int128 pw=1;for(long long i=0;i<b;i++)pw*=c;
 printf("%s\n",((__int128)a<pw)?"Yes":"No");return 0;}
