#include <bits/stdc++.h>
using namespace std;
int main(){
    long long X,Y; if(!(cin>>X>>Y)) return 0;
    if(llabs(X-Y)>1) cout<<"Alice\n"; else cout<<"Brown\n";
    return 0;
}
