#include <cstdio>
#include <algorithm>
int main(){long long A,B,C,X,Y;scanf("%lld %lld %lld %lld %lld",&A,&B,&C,&X,&Y);long long best=A*X+B*Y;long long M=std::max(X,Y);for(long long k=0;k<=2*M;k++){long long na=X-k/2;if(na<0)na=0;long long nb=Y-k/2;if(nb<0)nb=0;long long cost=k*C+na*A+nb*B;if(cost<best)best=cost;}printf("%lld\n",best);return 0;}
