#include <bits/stdc++.h>
using namespace std;
int main()
{
    long double x, y, u, v;
    cin >> x >> y >> u >> v;
    long double c = (x * u + y * v) / sqrt((x * x + y * y) * (u * u + v * v));
    c = max(-1.0L, min(1.0L, c));
    printf("%.12Lf\n", acos(c) * 180 / acos(-1.0L));
}
