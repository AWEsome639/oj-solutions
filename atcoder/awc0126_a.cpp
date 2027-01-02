#include <cstdio>
#include <iostream>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll D;cin>>N>>D;ll d2=D*D;int c=0;
 for(int i=0;i<N;i++){ll x,y;cin>>x>>y;if(x*x+y*y>d2)c++;}
 cout<<c<<endl;return 0;}
