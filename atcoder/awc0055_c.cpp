#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<long long>W(N),C(N);for(auto&x:W)cin>>x;for(auto&x:C)cin>>x;
sort(W.begin(),W.end());sort(C.begin(),C.end());
int i=0,j=0,cnt=0;
while(i<N&&j<N){if(W[i]<=C[j]){cnt++;i++;j++;}else j++;}
cout<<cnt<<"\n";return 0;}
