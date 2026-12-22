#include <bits/stdc++.h>
using namespace std;
int main(){long long S,D;while(scanf("%lld %lld",&S,&D)==2){long long lo=S,hi=S+2000000000LL;while(lo<hi){long long mid=lo+(hi-lo)/2;__int128 cnt=(__int128)(mid-S+1)*(S+mid)/2;if(cnt>=D)hi=mid;else lo=mid+1;}printf("%lld\n",lo);}return 0;}
