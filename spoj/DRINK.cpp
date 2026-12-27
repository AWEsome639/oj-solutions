#include <bits/stdc++.h>
using namespace std;

// Constants
const double cw = 4.19; // specific heat of water
const double ci = 2.09; // specific heat of ice
const double em = 335;  // fusion enthalpy

int main() {
    cout << fixed << setprecision(1);
    while (true) {
        double mw, mi, tw, ti;
        cin >> mw >> mi >> tw >> ti;
        if (mw == 0 && mi == 0 && tw == 0 && ti == 0) break;

        double M = mw + mi;
        // Initial energy relative to 0C liquid water
        double E = mw * cw * tw + mi * (ci * ti - em);

        double ice, water, T;
        if (E > 0) {
            // All water
            ice = 0.0;
            water = M;
            T = E / (M * cw);
        } else if (E < -em * M) {
            // All ice
            ice = M;
            water = 0.0;
            T = (E + em * M) / (M * ci);
        } else {
            // Mixture at 0C
            T = 0.0;
            ice = -E / em;
            water = M - ice;
        }

        // Round to 1 decimal
        auto rnd = [](double x) { double y = (x >= 0) ? floor(x * 10 + 0.5) : -floor(-x * 10 + 0.5); if (y == 0) y = 0.0; return y / 10; };
        cout << rnd(ice) << " g of ice and " << rnd(water) << " g of water at " << rnd(T) << " C" << endl;
    }
    return 0;
}
