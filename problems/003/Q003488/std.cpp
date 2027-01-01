#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b, p;
    cin >> a >> b >> p;
    long double r = p / 100.0L, s = 1 - r;
    long double x = 1, y = 1, u = 0, v = 0;
    for (int i = 1; i < a; ++i)
    {
        u += x;
        x *= r;
    }
    for (int i = 1; i < b; ++i)
    {
        v += y;
        y *= s;
    }
    long double d = x + y - x * y;
    long double f = (u + (1 - x) * v) / d, g = (v + (1 - y) * u) / d;
    printf("%.15Lf\n", 1 + r * f + s * g);
}
