#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    map<long long,int> cnt;
    int distinct=0, dup=0;
    for(int i=0;i<n;i++){
        char op[20]; long long k;
        scanf("%s %lld",op,&k);
        if(op[0]=='i'){
            if(cnt[k]==0) distinct++;
            cnt[k]++;
            if(cnt[k]==2) dup++;
        } else {
            auto it=cnt.find(k);
            if(it!=cnt.end() && it->second>0){
                if(it->second==2) dup--;
                it->second--;
                if(it->second==0){ distinct--; cnt.erase(it); }
            }
        }
        bool homo=dup>0, hetero=distinct>=2;
        const char* res;
        if(homo && hetero) res="both";
        else if(homo) res="homo";
        else if(hetero) res="hetero";
        else res="neither";
        printf("%s\n",res);
    }
    return 0;
}
