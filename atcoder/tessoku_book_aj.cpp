
#include <bits/stdc++.h>
using namespace std;
int main(){long long N,K;if(scanf("%lld %lld",&N,&K)!=2)return 0;
long long d=2*(N-1);
printf("%s\n",(K>=d&&(K-d)%2==0)?"Yes":"No");return 0;}
