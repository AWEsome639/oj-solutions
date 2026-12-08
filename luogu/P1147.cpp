#include <cstdio>
int main(){long long M;if(scanf("%lld",&M)!=1)return 0;
long long l=1,r=1,sum=1;
while(l<=M/2+1){
 if(sum==M&&l<r){printf("%lld %lld\n",l,r);sum-=l;l++;}
 else if(sum<M){r++;sum+=r;}
 else{sum-=l;l++;}
 if(r>M)break;}
return 0;}
