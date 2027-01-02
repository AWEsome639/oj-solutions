#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,Y,M;cin>>N>>Y>>M;int ny=Y,nm=M+1;if(nm==13){nm=1;ny=Y+1;}
long long a=0,b=0;
for(int i=0;i<N;i++){int Ay,By,Py,Qy;long long C;cin>>Ay>>By>>Py>>Qy>>C;
 if(Py==Y&&Qy==M)a+=C;else if(Py==ny&&Qy==nm)b+=C;}
cout<<a<<" "<<b<<"\n";return 0;}
