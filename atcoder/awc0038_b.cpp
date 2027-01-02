#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,K; if(!(cin>>N>>K)) return 0;
 vector<long long> D(N); for(int i=0;i<N;i++) cin>>D[i];
 sort(D.begin(),D.end());
 long long sum=0; for(int i=0;i<N;i++) sum+=D[i];
 long long give=0; for(int i=0;i<K;i++) give+=D[i];
 cout<<sum-give<<"\n"; return 0;}
