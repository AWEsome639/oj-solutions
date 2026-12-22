#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll N,K;if(!(cin>>N>>K))return 0;ll lo=0,hi=2000000000LL;
 while(lo<hi){ll mid=(lo+hi)/2;__int128 s=(__int128)(mid+1)*N+(__int128)mid*(mid+1)/2;if(s>=K)hi=mid;else lo=mid+1;}
 cout<<lo<<"\n";return 0;}
