#include <iostream>
#include <cstdlib>
using namespace std;
int main(){long long A,V,B,W,T;cin>>A>>V>>B>>W>>T;long long d=llabs(A-B);if(V>W&&(V-W)*T>=d)cout<<"YES"<<endl;else cout<<"NO"<<endl;}
