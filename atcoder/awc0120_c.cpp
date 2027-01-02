#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;cin>>N;vector<int>P(N+1,0);
 for(int i=2;i<=N;i++)cin>>P[i];
 vector<ll>V(N+1);for(int i=1;i<=N;i++)cin>>V[i];
 vector<ll>child(N+1,0);
 for(int i=2;i<=N;i++)child[P[i]]+=V[i];
 for(int i=1;i<=N;i++)if(V[i]<child[i]){cout<<"No"<<endl;return 0;}
 cout<<"Yes"<<endl;return 0;}
