#include<bits/stdc++.h>
int main(){int T;scanf("%d",&T);for(int i=1;i<=T;i++){long long k,t;scanf("%lld",&k);t=2*k*(k-1);printf("Pyramid E. Nro# %d: %lld\nTringus: %lld\n",i,t+(2*k*k*k+k)/3,t);}}
