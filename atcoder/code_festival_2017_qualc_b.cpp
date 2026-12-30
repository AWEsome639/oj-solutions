#include <iostream>
using namespace std;
int main(){int n;cin>>n;long long tot=1,odd=1;for(int i=0;i<n;i++){long long a;cin>>a;tot*=3;if(a%2==0)odd*=2;}cout<<tot-odd<<endl;}
