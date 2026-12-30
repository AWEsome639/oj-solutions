#include <iostream>
#include <vector>
using namespace std;
int main(){int n;cin>>n;vector<long long>a(n),b(n);for(auto&x:a)cin>>x;for(auto&x:b)cin>>x;long long m=0,cur=0;for(int i=0;i<n;i++){if(a[i]>m)m=a[i];long long v=m*b[i];if(v>cur)cur=v;cout<<cur<<endl;}}
