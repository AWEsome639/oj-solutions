#include <bits/stdc++.h>
using namespace std;

int guessRound(array<int,3> t){
    vector<int> w;
    while(true){
        int mx=0;
        for(int i=1;i<3;i++) if(t[i]>t[mx]) mx=i;
        int o1=(mx+1)%3, o2=(mx+2)%3;
        w.push_back(mx);
        if(t[o1]==t[o2]) break;
        t[mx]=abs(t[o1]-t[o2]);
    }
    int r=w.back()+1;
    for(int i=(int)w.size()-2;i>=0;i--){
        int p=w[i];
        r++;
        while((r-1)%3!=p) r++;
    }
    return r;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N,M;
    while(cin>>N>>M){
        if(N==-1&&M==-1) break;
        int win=(N-1)%3;
        vector<array<int,3>> ans;
        for(int x=1;x<M;x++){
            int y=M-x;
            array<int,3> t;
            if(win==0) t={M,x,y};
            else if(win==1) t={x,M,y};
            else t={x,y,M};
            if(guessRound(t)==N) ans.push_back(t);
        }
        sort(ans.begin(),ans.end(),[](const array<int,3>&a,const array<int,3>&b){
            if(a[0]!=b[0]) return a[0]<b[0];
            return a[1]<b[1];
        });
        cout<<ans.size()<<"\n";
        for(auto&t:ans) cout<<t[0]<<" "<<t[1]<<" "<<t[2]<<"\n";
    }
    return 0;
}
// Time: O(M * R), Memory: O(R)
