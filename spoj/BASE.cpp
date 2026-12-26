#include <bits/stdc++.h>
using namespace std;
int main(){
    string s; int from, to;
    while(cin >> s >> from >> to){
        unsigned long long val=0;
        bool bad=false;
        for(char ch: s){
            int d;
            if(ch>='0'&&ch<='9') d=ch-'0';
            else if(ch>='A'&&ch<='F') d=ch-'A'+10;
            else if(ch>='a'&&ch<='f') d=ch-'a'+10;
            else { bad=true; break; }
            if(d>=from){ bad=true; break; }
            val = val*(unsigned long long)from + (unsigned long long)d;
        }
        if(bad){ cout << setw(7) << "ERROR" << '\n'; continue; }
        const char* digs="0123456789ABCDEF";
        string out;
        if(val==0) out="0";
        else {
            unsigned long long x=val;
            while(x){ out += digs[x % (unsigned)to]; x /= (unsigned)to; }
            reverse(out.begin(), out.end());
        }
        if(out.size()>7) cout << setw(7) << "ERROR" << '\n';
        else cout << setw(7) << out << '\n';
    }
    return 0;
}
