#include <cstdio>
#include <iostream>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll K;cin>>N>>K;int c=0;
 for(int i=0;i<N;i++){ll a;cin>>a;if(a%K==0)c++;}
 cout<<c<<endl;return 0;}
