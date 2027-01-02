#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long M;if(scanf("%d %lld",&N,&M)!=2)return 0;string out;for(int i=0;i<N;i++){long long a;scanf("%lld",&a);char buf[64];sprintf(buf,"%lld %lld\n",a/M,a%M);out+=buf;}fputs(out.c_str(),stdout);return 0;}