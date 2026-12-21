#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;vector<long long>a(n);map<long long,int> cnt;for(auto&x:a){cin>>x;cnt[x]++;}long long best=-1;int idx=-1;for(int i=0;i<n;i++){if(cnt[a[i]]==1){if(a[i]>best){best=a[i];idx=i+1;}}}cout<<idx<<"\n";return 0;}
