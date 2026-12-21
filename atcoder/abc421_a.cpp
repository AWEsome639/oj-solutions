#include <bits/stdc++.h>
using namespace std;
int main(){int N,X;string Y;cin>>N;vector<string>S(N+1);for(int i=1;i<=N;i++)cin>>S[i];cin>>X>>Y;cout<<(S[X]==Y?"Yes":"No")<<"\n";return 0;}
