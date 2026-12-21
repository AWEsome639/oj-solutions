#include <bits/stdc++.h>
using namespace std;
int main(){int N,L,R;string S;cin>>N>>L>>R>>S;bool ok=true;for(int i=L-1;i<R;i++)if(S[i]!='o')ok=false;cout<<(ok?"Yes":"No")<<"\n";return 0;}
