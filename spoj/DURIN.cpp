#include <cstdio>
#include <string>
#include <vector>
#include <iostream>
using namespace std;
int main(){
    string key, hole;
    if(!getline(cin,key)) return 0;
    if(!getline(cin,hole)) return 0;
    while(!key.empty()&&(key.back()=='\r'||key.back()==' ')) key.pop_back();
    while(!hole.empty()&&(hole.back()=='\r'||hole.back()==' ')) hole.pop_back();
    if(key.empty()||hole.empty()){ printf("0\n"); return 0; }
    int m=(int)key.size(), n=(int)hole.size();
    if(m>n){ printf("0\n"); return 0; }
    const long long MOD=1000000007LL;
    vector<int> fail(m,0);
    for(int i=1;i<m;i++){
        int j=fail[i-1];
        while(j>0&&key[i]!=key[j]) j=fail[j-1];
        if(key[i]==key[j]) j++;
        fail[i]=j;
    }
    vector<int> pos; pos.reserve(64);
    vector<long long> cum; cum.reserve(64);
    long long total=0;
    int j=0;
    for(int i=0;i<n;i++){
        while(j>0&&hole[i]!=key[j]) j=fail[j-1];
        if(hole[i]==key[j]) j++;
        if(j==m){
            int start=i-m+1;
            int limit=start-m;
            long long s=0;
            int lo=0,hi=(int)pos.size()-1,best=-1;
            while(lo<=hi){
                int mid=(lo+hi)>>1;
                if(pos[mid]<=limit){ best=mid; lo=mid+1; } else hi=mid-1;
            }
            if(best>=0) s=cum[best];
            long long w=(s+1)%MOD;
            long long pcum = cum.empty()?0LL:cum.back();
            cum.push_back((pcum + s + 1)%MOD);
            pos.push_back(start);
            total=(total+w)%MOD;
            j=fail[m-1];
        }
    }
    printf("%lld\n",total%MOD);
    return 0;
}
