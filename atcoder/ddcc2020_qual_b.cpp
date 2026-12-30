#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;
int main(){int n;cin>>n;vector<long long> a(n);for(auto&x:a)cin>>x;long long tot=0;for(auto x:a)tot+=x;long long pre=0,best=-1;for(int i=0;i<n-1;i++){pre+=a[i];long long d=llabs(2*pre-tot);if(best<0||d<best)best=d;}cout<<best<<endl;}
