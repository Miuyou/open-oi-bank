#include <bits/stdc++.h>
using namespace std;
using ld = long double;
int main()
{
    long long u, v, h, r;
    cin >> u >> v >> h >> r;
    if (h >= r)
    {
        cout << u + v << "\n";
        return 0;
    }
    ld x = sqrtl(u * u + h * h - r * r), y = sqrtl(v * v + h * h - r * r);
    ld t = acosl(-1.L) - atan2l(h, u) - atan2l(h, v);
    t -= atan2l(x, r) + atan2l(y, r);
    printf("%.12Lf\n", x + y + r * t);
}
