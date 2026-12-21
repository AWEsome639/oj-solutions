#include <bits/stdc++.h>
using namespace std;
int main(){string T,U;cin>>T>>U;int n=T.size(),m=U.size();for(int p=0;p+m<=n;p++){bool ok=true;for(int i=0;i<m;i++){char c=T[p+i];if(c!='?'&&c!=U[i]){ok=false;break;}}if(ok){cout<<"Yes\n";return 0;}}cout<<"No\n";return 0;}
