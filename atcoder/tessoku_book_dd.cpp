#include <bits/stdc++.h>
using namespace std;
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;
long long r=N/3+N/5+N/7-N/15-N/21-N/35+N/105;printf("%lld\n",r);return 0;}
