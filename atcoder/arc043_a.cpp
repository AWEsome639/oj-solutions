#include <cstdio>
#include <algorithm>
int main(){int n;long long A,B;scanf("%d %lld %lld",&n,&A,&B);long long mn=(long long)4e18,mx=-1;double sum=0;for(int i=0;i<n;i++){long long s;scanf("%lld",&s);sum+=s;if(s<mn)mn=s;if(s>mx)mx=s;}if(mx==mn){printf("-1\n");return 0;}double P=(double)B/(double)(mx-mn);double Q=(double)A-P*sum/(double)n;printf("%.10f %.10f\n",P,Q);return 0;}
