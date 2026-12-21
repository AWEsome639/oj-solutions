#include <bits/stdc++.h>
using namespace std;
int main(){int A,B,C,D;cin>>A>>B>>C>>D;bool ok=(C<A)||(C==A&&D<B);cout<<(ok?"Yes":"No")<<"\n";return 0;}
