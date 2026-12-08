// P1619 解一元二次方程的烦恼
// 读入若干行乱码：把每行里的数字字符按顺序拼成 N。读到没有数字的行即结束。
// 对每组：先输出 "Enter the number="，再判断素性（输出 "Prime? Yes!"/"No!"）；
// 质数或 N<2 就此结束；否则 N>4e7 输出 "The number is too large!"；
// 否则分解质因数，按 "N=p1^e1*p2^e2..." 输出。每组处理后空一行。
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main(){
    string line;
    while(getline(cin,line)){
        printf("Enter the number=\n");
        string digs;
        for(char c:line) if(c>='0'&&c<='9') digs.push_back(c);
        if(digs.empty()) break;
        // 去前导零
        size_t p=0;
        while(p+1<digs.size() && digs[p]=='0') p++;
        digs=digs.substr(p);
        bool big = (digs.size()>8) || (digs.size()==8 && digs>"40000000");
        if(big){
            printf("Prime? No!\nThe number is too large!\n\n");
            continue;
        }
        long long n=0;
        for(char c:digs) n=n*10+(c-'0');
        if(n<2){ printf("Prime? No!\n\n"); continue; }
        // 试除判素 / 分解
        bool prime=true;
        vector<pair<long long,int>> fac;
        long long rem=n;
        for(long long d=2; d*d<=rem; d++){
            if(rem%d==0){
                prime=false;
                int e=0; while(rem%d==0){ rem/=d; e++; }
                fac.push_back({d,e});
            }
        }
        if(rem>1){ if(rem!=n) prime=false; fac.push_back({rem,1}); }
        if(prime){ printf("Prime? Yes!\n\n"); continue; }
        printf("Prime? No!\n");
        printf("%lld=", n);
        for(size_t i=0;i<fac.size();i++){
            if(i) printf("*");
            printf("%lld^%d", fac[i].first, fac[i].second);
        }
        printf("\n\n");
    }
    return 0;
}
