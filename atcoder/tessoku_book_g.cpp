#include <bits/stdc++.h>
using namespace std;
int main(){int d,n;cin>>d;cin>>n;vector<long long>df(d+2,0);
for(int i=0;i<n;i++){int l,r;cin>>l>>r;df[l]++;df[r+1]--;}
long long c=0;for(int i=1;i<=d;i++){c+=df[i];cout<<c<<"\n";}}
