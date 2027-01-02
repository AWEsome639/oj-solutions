#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0; int c=0;
 for(int i=0;i<N;i++){string t,s;cin>>t>>s; if(t!=s) c++;}
 cout<<c<<"\n"; return 0;}
