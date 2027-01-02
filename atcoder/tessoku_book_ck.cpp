#include <bits/stdc++.h>
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;
double lo=0,hi=1e6;
for(int it=0;it<200;it++){double mid=(lo+hi)/2;if(mid*mid*mid+mid<N)lo=mid;else hi=mid;}
printf("%.6f\n",(lo+hi)/2);return 0;}
