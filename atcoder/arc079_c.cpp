#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(!(cin>>N)) return 0;
    vector<long long> a(N);
    for(int i=0;i<N;i++) cin>>a[i];
    long long ans=0;
    while(true){
        bool changed=false;
        for(int i=0;i<N;i++){
            if(a[i]>=N){
                long long c=a[i]/N;
                a[i]-=c*(long long)N;
                for(int j=0;j<N;j++) if(j!=i) a[j]+=c;
                ans+=c;
                changed=true;
            }
        }
        if(!changed) break;
    }
    cout<<ans<<"\n";
    return 0;
}
