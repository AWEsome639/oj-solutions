#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;
for(int i=0;i<N;i++){string s;long long k;cin>>s>>k;bool on=(s=="Yes");if(k%2==1)on=!on;cout<<(on?"Yes":"No")<<"\n";}
return 0;}
