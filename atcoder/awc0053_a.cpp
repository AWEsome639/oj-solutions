#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;long long s=0;for(int i=0;i<N;i++){long long a;cin>>a;s+=a;}
cout<<(s%2?"Takahashi":"Aoki")<<"\n";return 0;}
