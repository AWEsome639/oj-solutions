#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long L;cin>>N>>L;long long best=-1;int idx=-1;
for(int i=1;i<=N;i++){long long d;cin>>d;if(d<=L&&d>best){best=d;idx=i;}}
cout<<idx<<"\n";return 0;}
