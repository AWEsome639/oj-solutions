#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
string S;cin>>S;int n=S.size();
for(int i=0;i<n;){int j=i;while(j<n&&S[j]==S[i])j++;int c=j-i;
 cout<<S[i];if(c>1)cout<<c;i=j;}
cout<<"\n";return 0;}
