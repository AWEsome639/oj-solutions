#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K; if(scanf("%d %lld",&N,&K)!=2) return 0;
    vector<long long> a(N);
    for(int i=0;i<N;i++) scanf("%lld",&a[i]);
    sort(a.begin(),a.end(),greater<long long>());
    __int128 ans=0; long long cur=a[0], cnt=1;
    for(int i=1;i<N;i++){
        long long nxt=a[i];
        long long diff=cur-nxt;
        __int128 total=(__int128)cnt*diff;
        if((__int128)K>=total){
            K-=(long long)total;
            ans+=(__int128)cnt*(cur+nxt+1)*diff/2;
            cur=nxt; cnt++;
        }else{
            long long full=K/cnt, rem=K%cnt;
            ans+=(__int128)cnt*(2*cur-full+1)*full/2;
            ans+=(__int128)rem*(cur-full);
            K=0; break;
        }
    }
    if(K>0){
        __int128 total=(__int128)cnt*cur;
        if((__int128)K>=total){
            ans+=(__int128)cnt*cur*(cur+1)/2;
        }else{
            long long full=K/cnt, rem=K%cnt;
            ans+=(__int128)cnt*(2*cur-full+1)*full/2;
            ans+=(__int128)rem*(cur-full);
        }
    }
    string s; if(ans==0) s="0"; else { while(ans>0){ s.push_back('0'+(int)(ans%10)); ans/=10; } reverse(s.begin(),s.end()); }
    printf("%s\n",s.c_str());
    return 0;
}
