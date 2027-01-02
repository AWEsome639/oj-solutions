#include <cstdio>
#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;cin>>N;vector<ll>A(N),P(N,0),B(N),acc(N);
 for(int i=0;i<N;i++)cin>>A[i];
 for(int i=1;i<N;i++){int p;cin>>p;P[i]=p-1;}
 for(int i=0;i<N;i++)cin>>B[i];
 acc[0]=A[0];
 for(int i=1;i<N;i++)acc[i]=acc[P[i]]+A[i];
 ll ans=0;
 for(int i=1;i<N;i++)ans+=B[i]*acc[i];
 cout<<ans<<endl;return 0;}
