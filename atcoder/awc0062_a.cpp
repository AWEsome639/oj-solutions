#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N;long long M,K;cin>>N>>M>>K;long long cap=0;
for(int i=0;i<N;i++){long long a;cin>>a;cap+=a/K;}
cout<<(cap>=M?"Yes":"No")<<"\n";return 0;}
