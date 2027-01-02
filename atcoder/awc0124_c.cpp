#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;typedef __int128 lll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll M;cin>>N>>M;
 vector<ll>R(N);lll S=0;ll mx=0;
 for(int i=0;i<N;i++){cin>>R[i];S+=R[i];if(R[i]>mx)mx=R[i];}
 if((lll)M>S){cout<<-1<<endl;return 0;}
 lll need=S-(lll)M;
 sort(R.begin(),R.end());
 ll lo=0,hi=mx;
 while(lo<hi){ll mid=(lo+hi)/2;lll t=0;for(int i=0;i<N;i++){t+=min(R[i],mid);if(t>=need)break;}
  if(t>=need)hi=mid;else lo=mid+1;}
 cout<<lo<<endl;return 0;}
