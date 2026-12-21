#include <bits/stdc++.h>
using namespace std;
long long g_(long long a,long long b){ while(b){ long long t=a%b; a=b; b=t; } return a; }
int main(){ int T; scanf("%d",&T); while(T--){ long long A,B; scanf("%lld %lld",&A,&B); long long g=g_(A,B); printf("%lld %lld\n", B/g, A/g); } return 0; }
