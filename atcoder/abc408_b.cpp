#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;set<int> s;for(int i=0;i<n;i++){int a;cin>>a;s.insert(a);}cout<<s.size()<<"\n";bool f=true;for(int x:s){if(!f)cout<<" ";cout<<x;f=false;}cout<<"\n";return 0;}
