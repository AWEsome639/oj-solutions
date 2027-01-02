#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N;long long X;cin>>N>>X;long long s=0;
for(int i=1;i<=N;i++){long long a;cin>>a;s+=a;if(s>=X){cout<<i<<"\n";return 0;}}
cout<<-1<<"\n";return 0;}
