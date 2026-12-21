#include <bits/stdc++.h>
using namespace std;
int main(){long long a,b,c;while(scanf("%lld %lld %lld",&a,&b,&c)==3 && (a||b||c)){if(b-a==c-b) printf("AP %lld\n",2*c-b); else printf("GP %lld\n",c*c/b);}return 0;}
