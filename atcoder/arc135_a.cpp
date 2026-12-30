#include <cstdio>
#include <map>
using namespace std;
const long long MOD=998244353;
map<long long,long long> memo;
long long f(long long x){if(x<=1)return 1;if(x<=3)return x;auto it=memo.find(x);if(it!=memo.end())return it->second;long long r=f(x/2)*f((x+1)/2)%MOD;memo[x]=r;return r;}
int main(){long long X;if(scanf("%lld",&X)!=1)return 0;printf("%lld\n",f(X));return 0;}
