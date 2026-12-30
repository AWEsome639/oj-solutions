#include <iostream>
#include <string>
using namespace std;
int main(){string a;long long b;cin>>a>>b;long long i=(b-1)%(long long)a.size();cout<<a[(size_t)i]<<endl;}
