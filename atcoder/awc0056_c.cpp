#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long K;cin>>N>>K;vector<long long>A(N);for(auto&x:A)cin>>x;
int best=0,l=0;long long s=0;
for(int r=0;r<N;r++){s+=A[r];while(s>K){s-=A[l];l++;}best=max(best,r-l+1);}
cout<<best<<"\n";return 0;}
