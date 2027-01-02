#include <cstdio>
#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;typedef __int128 lll;
ll gcdd(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;cin>>N;vector<ll>T(N);
 for(int i=0;i<N;i++)cin>>T[i];
 lll R=1;
 for(int i=0;i<N;i++){ll d=gcdd(T[0],T[i]);ll need=T[i]/d;
   R=R/gcdd((ll)R,need)*need;}
 // print __int128
 lll x=R;if(x==0){cout<<"0/1"<<endl;return 0;}
 string s;while(x>0){s.push_back('0'+(int)(x%10));x/=10;}
 for(int i=(int)s.size()-1;i>=0;i--)cout<<s[i];
 cout<<"/1"<<endl;return 0;}
