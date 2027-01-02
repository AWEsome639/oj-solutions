#include <bits/stdc++.h>
using namespace std;

int main(){int N,M;cin>>N>>M;vector<long long>C(N);vector<int>K(N);for(int i=0;i<N;i++)cin>>C[i]>>K[i];vector<int>cnt(N,0);long long tot=0;for(int j=0;j<M;j++){int p;cin>>p;--p;if(cnt[p]<K[p]){cnt[p]++;tot+=C[p];}}cout<<tot<<"\n";return 0;}
