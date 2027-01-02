#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<long long>A(N);for(auto&x:A)cin>>x;
int best=1,cur=1;for(int i=1;i<N;i++){if(A[i]>A[i-1])cur++;else cur=1;best=max(best,cur);}
cout<<best<<"\n";return 0;}
