#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a,b;
    while(getline(cin,a)){
        if(!a.empty() && a.back()=='\r') a.pop_back();
        if(!getline(cin,b)) break;
        if(!b.empty() && b.back()=='\r') b.pop_back();
        int n=(int)a.size(), m=(int)b.size();
        int best=0;
        vector<int> prev(m+1,0), cur(m+1,0);
        for(int i=1;i<=n;i++){
            cur.assign(m+1,0);
            for(int j=1;j<=m;j++){
                if(a[i-1]==b[j-1]){
                    cur[j]=prev[j-1]+1;
                    if(cur[j]>best) best=cur[j];
                }
            }
            swap(prev,cur);
        }
        cout<<best<<"\n";
    }
    return 0;
}
