#include <bits/stdc++.h>
using namespace std;
int main(){int N;cin>>N;long long s=0;for(int i=1;i<=N;i++){long long v=1LL*i*i*i;if(i%2)s-=v;else s+=v;}cout<<s<<"\n";return 0;}
