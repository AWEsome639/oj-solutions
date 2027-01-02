#include <bits/stdc++.h>
using namespace std;
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;
 long long om=0,x=N;
 for(long long p=2;p*p<=x;p++){while(x%p==0){om++;x/=p;}}
 if(x>1)om++;
 long long k=0,p2=1;while(p2<om){p2*=2;k++;}
 printf("%lld\n",k);return 0;}
