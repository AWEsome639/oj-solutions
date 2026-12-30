#include <cstdio>
int main(){int T;scanf("%d",&T);while(T--){long long N;scanf("%lld",&N);long long x=N;int c=0;for(long long p=2;p*p<=x;p++){if(x%p==0){c++;while(x%p==0)x/=p;}if(c>=2)break;}if(x>1)c++;printf("%s\n",c>=2?"Yes":"No");}return 0;}
