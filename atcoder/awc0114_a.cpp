#include <bits/stdc++.h>
using namespace std;
int main(){int N;cin>>N;vector<pair<int,int>>a(N);int mx=0;
 for(int i=0;i<N;i++){cin>>a[i].first>>a[i].second;mx=max(mx,abs(a[i].first));}
 long long best=0;
 for(int R=0;R<=mx;R++){long long sum=0;for(auto&p:a)if(abs(p.first)<=R)sum+=p.second;best=max(best,sum-(long long)R*R);}
 cout<<best<<endl;return 0;}
