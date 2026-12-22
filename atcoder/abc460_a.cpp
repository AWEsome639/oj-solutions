#include <bits/stdc++.h>
using namespace std;
int main(){long long N,M;if(scanf("%lld %lld",&N,&M)!=2)return 0;int c=0;while(M!=0){long long x=N%M;M=x;c++;}printf("%d\n",c);return 0;}
