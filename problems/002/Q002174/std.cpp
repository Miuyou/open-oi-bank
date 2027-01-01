#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, d;
    cin >> a >> b >> d;
    long long x = abs(a - b);
    long double t = asinl((long double)x / d);
    long double ans = 2 * sqrtl(d * d - x * x) + acosl(-1.L) * (a + b) + 2 * t * x;
    printf("%.12Lf\n", ans);
}
