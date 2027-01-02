#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,K;
if(!(cin>>N>>K)) return 0;
vector<long long> d;
long long sumF=0;
for(int i=0;i<N;i++){ long long f,b; cin>>f>>b; sumF+=f; d.push_back(b-f); }
sort(d.begin(), d.end(), greater<long long>());
long long add=0;
for(int i=0;i<K;i++) add+=d[i];
cout<<sumF+add<<'\n';
return 0;}
