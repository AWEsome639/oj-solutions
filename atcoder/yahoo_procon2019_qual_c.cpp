#include <cstdio>
int main(){long long K,A,B;if(scanf("%lld %lld %lld",&K,&A,&B)!=3)return 0;long long ans=K+1;if(B-A>=2&&K>=A-1){long long r=K-(A-1);ans=A+(r/2)*(B-A)+(r%2);}printf("%lld\n",ans);return 0;}
