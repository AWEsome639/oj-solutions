#include <bits/stdc++.h>
using namespace std;
int main(){
    int c;
    if(scanf("%d",&c)!=1) return 0;
    while(c--){
        char s[1205]; scanf("%s",s);
        const long long BASE=1000000000LL;
        vector<long long> a(1,0);
        for(char *p=s;*p;p++){
            long long carry=*p-'0';
            for(size_t i=0;i<a.size();i++){
                long long v=a[i]*10+carry;
                a[i]=v%BASE;
                carry=v/BASE;
            }
            if(carry) a.push_back(carry);
        }
        // add 1
        long long carry=1;
        for(size_t i=0;i<a.size() && carry;i++){
            a[i]+=carry;
            carry=a[i]/BASE;
            a[i]%=BASE;
        }
        if(carry) a.push_back(carry);
        int bits=0, ones=0;
        while(!(a.size()==1 && a[0]==0)){
            long long rem=0;
            for(int i=(int)a.size()-1;i>=0;i--){
                long long cur=rem*BASE+a[i];
                a[i]=cur/2;
                rem=cur%2;
            }
            bits++;
            if(rem) ones++;
            while(a.size()>1 && a.back()==0) a.pop_back();
        }
        printf("%d\n", bits+ones-2);
    }
    return 0;
}
