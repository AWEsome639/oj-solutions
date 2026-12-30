#include <iostream>
#include <vector>
using namespace std;
int main(){int n;cin>>n;vector<long long> c(n+1,0);for(int x=1;x<=100;x++)for(int y=1;y<=100;y++)for(int z=1;z<=100;z++){long long v=(long long)x*x+(long long)y*y+(long long)z*z+(long long)x*y+(long long)y*z+(long long)z*x;if(v<=n)c[v]++;}for(int i=1;i<=n;i++)cout<<c[i]<<endl;}
