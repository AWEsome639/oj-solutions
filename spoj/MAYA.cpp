#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    while(cin >> n && n){
        string line;
        getline(cin, line);
        vector<long long> d(n);
        for(int i=0;i<n;i++){
            do { getline(cin, line); } while(line.empty() && cin);
            if(!line.empty() && line.back()=='\r') line.pop_back();
            long long v=0;
            for(char ch: line){
                if(ch=='.') v+=1;
                else if(ch=='-') v+=5;
            }
            d[i]=v;
        }
        long long ans=0, w=1;
        for(int i=n-1;i>=0;i--){
            ans += d[i]*w;
            if(i>0){
                if(w==1) w=20;
                else if(w==20) w=360;
                else w*=20;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
