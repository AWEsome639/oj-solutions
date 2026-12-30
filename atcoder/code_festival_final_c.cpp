#include <cstdio>
#include <cmath>
typedef long long ll;
typedef __int128 lll;
ll cnt;
int main(){ll A;scanf("%lld",&A);for(int L=2;L<=17;L++){ll lo=1;for(int i=1;i<L;i++)lo*=10;if(lo> A)break;ll hi=lo*10-1;double cap=pow((double)A,1.0/(L-1));ll hi2=(ll)cap;if(hi2<hi)hi=hi2;if(hi>=lo){for(ll k=lo;k<=hi;k++){lll val=0,t=k;ll digs[20];int d=0;while(t){digs[d++]=t%10;t/=10;}for(int i=d-1;i>=0;i--){val=val*(lll)k+digs[i];if(val>A)break;}if(val==A){printf("%lld\n",k);return 0;}}}}printf("-1\n");return 0;}
