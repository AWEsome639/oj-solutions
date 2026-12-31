#include <cstdio>
#include <cstdlib>
static const long long MD=1000000007LL;
static long long pw(long long b,long long e){b%=MD;if(b<0)b+=MD;long long r=1%MD;
 while(e>0){if(e&1)r=r*b%MD;b=b*b%MD;e>>=1;}return r;}
int main(){
 int T;if(scanf("%d",&T)!=1)return 0;
 for(int t=1;t<=T;t++){
  long long N,M;scanf("%lld %lld",&N,&M);
  long long invN=pw(N,MD-2);
  long long q=( (N-1)%MD )*invN%MD;
  long long p=pw(q,M);
  long long ans=(N%MD)*((1-p+MD)%MD)%MD;
  printf("Case %d: %lld\n",t,ans);
 }
 return 0;
}
