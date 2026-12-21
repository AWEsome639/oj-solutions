#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;bool in=false;int c=0;while(n--){string s;cin>>s;if(s=="login")in=true;else if(s=="logout")in=false;else if(s=="private"&&!in)c++;}cout<<c<<"\n";return 0;}
