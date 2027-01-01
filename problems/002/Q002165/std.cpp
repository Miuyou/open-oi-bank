#include <bits/stdc++.h>
using namespace std;
int main()
{
    double a, b, c, d, l, r;
    cin >> a >> b >> c >> d >> l >> r;
    double x = (a * d + c * b) / (b + d);
    x = max(l, min(r, x));
    printf("%.12f\n", hypot(x - a, b) + hypot(x - c, d));
}
