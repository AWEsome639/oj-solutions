#include <bits/stdc++.h>
using namespace std;
int main(){
    string line;
    bool have=false;
    long double px=0,py=0,total=0;
    while(getline(cin,line)){
        size_t lp=line.find('(');
        if(lp==string::npos) continue;
        size_t comma=line.find(',', lp);
        size_t rp=line.find(')', comma);
        if(comma==string::npos || rp==string::npos) continue;
        string sx=line.substr(lp+1, comma-lp-1);
        string sy=line.substr(comma+1, rp-comma-1);
        long double x=strtold(sx.c_str(), nullptr);
        long double y=strtold(sy.c_str(), nullptr);
        if(!have){ px=x; py=y; have=true; continue; }
        total += hypotl(x-px, y-py);
        printf("The salesman has traveled a total of %.3Lf kilometers.\n", total);
        px=x; py=y;
    }
    return 0;
}
