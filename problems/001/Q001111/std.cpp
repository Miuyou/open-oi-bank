#include <bits/stdc++.h>
using namespace std;
int main()
{
    double a, b, c;
    cin >> a >> b >> c;
    double t = 2 * c / (sqrt(b * b + 4 * a * c) + b);
    printf("%.15f\n", t);
}
