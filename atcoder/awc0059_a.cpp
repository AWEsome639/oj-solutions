#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<long long>A(N);for(auto&x:A)cin>>x;
vector<char>alive(N,1);int cnt=N;
for(int i=0;i+1<N;i++){
 if(!alive[i]||!alive[i+1])continue;
 if(A[i]==A[i+1])continue;
 if(A[i]>A[i+1]){A[i]+=A[i+1]/2;alive[i+1]=0;cnt--;}
 else{A[i+1]+=A[i]/2;alive[i]=0;cnt--;}}
cout<<cnt<<"\n";return 0;}
