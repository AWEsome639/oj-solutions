#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    if (!(cin >> n)) return 0;
    const double EPS = 1e-9;
    while (n--) {
        int credit[6];
        long long totalCredits = 0;
        for (int i = 0; i < 6; ++i) { cin >> credit[i]; totalCredits += credit[i]; }
        long long weighted = 0;
        bool failed = false;
        for (int sub = 0; sub < 6; ++sub) {
            vector<double> ass;
            for (int j = 0; j < 3; ++j) {
                string tok; cin >> tok;
                if (tok != "ab") ass.push_back(stod(tok));
            }
            string tokFinal, tokAtt;
            cin >> tokFinal >> tokAtt;
            double finalMark = stod(tokFinal);
            double attendance = stod(tokAtt);
            sort(ass.begin(), ass.end(), greater<double>());
            double sumBest = 0;
            for (int j = 0; j < (int)ass.size() && j < 2; ++j) sumBest += ass[j];
            double internalScore = sumBest * 45.0 / 40.0;
            double finalScore = finalMark * 50.0 / 100.0;
            double attMark = 0;
            if (attendance + EPS < 51.0) attMark = 5;
            else if (attendance + EPS < 61.0) attMark = 4;
            else if (attendance + EPS < 71.0) attMark = 3;
            else if (attendance + EPS < 81.0) attMark = 2;
            else if (attendance + EPS < 91.0) attMark = 1;
            else attMark = 0;
            double total = internalScore + finalScore + attMark;
            int points;
            if (total + EPS >= 91.0) points = 10;
            else if (total + EPS >= 81.0) points = 9;
            else if (total + EPS >= 71.0) points = 8;
            else if (total + EPS >= 61.0) points = 7;
            else if (total > 50.0 + EPS) points = 6;
            else if (fabs(total - 50.0) <= EPS) points = 5;
            else points = 0;
            if (points == 0) failed = true;
            weighted += (long long)credit[sub] * points;
        }
        long long scaled = weighted * 100;
        long long q = scaled / totalCredits;
        long long rem = scaled % totalCredits;
        if (2 * rem >= totalCredits) ++q;
        printf("%s, %lld.%02lld\n", failed ? "FAILED" : "PASSED", q / 100, q % 100);
    }
    return 0;
}
