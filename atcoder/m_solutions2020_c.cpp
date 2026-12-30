#include <iostream>
#include <vector>
using namespace std;
int main(){int n,k;cin>>n>>k;vector<long long>a(n);for(auto&x:a)cin>>x;for(int i=k;i<n;i++)cout<<(a[i]>a[i-k]?"Yes":"No")<<endl;}
