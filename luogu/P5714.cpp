// P5714 Obesity: read weight m (kg) and height h (m), compute BMI = m / h / h.
// Under 18.5 print Underweight, from 18.5 to 24 print Normal, from 24 up print
// the BMI value using the default cout precision, a newline, then Overweight.
#include <cstdio>
int main() {
    double m, h;
    if (scanf("%lf %lf", &m, &h) != 2) return 0;
    double bmi = m / (h * h);
    if (bmi < 18.5) {
        printf("Underweight\n");
    } else if (bmi < 24.0) {
        printf("Normal\n");
    } else {
        printf("%.6g\nOverweight\n", bmi);
    }
    return 0;
}
