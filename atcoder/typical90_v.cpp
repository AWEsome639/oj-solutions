#include <bits/stdc++.h>
using namespace std;
int main(){long long A,B,C;if(scanf("%lld %lld %lld",&A,&B,&C)!=3)return 0;
 long long g=std::gcd(A,std::gcd(B,C));
 printf("%lld\n",(A/g-1)+(B/g-1)+(C/g-1));return 0;}
