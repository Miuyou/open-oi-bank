#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long r, R, d;
    cin >> r >> R >> d;
    long double ans = 0;
    if (d < R)
    {
        long double a = sqrtl(R * R - d * d);
        if (d >= r)
            ans = 2 * a;
        else
        {
            long double b = sqrtl(r * r - d * d);
            ans = 2 * (R * R - r * r) / (a + b);
        }
    }
    printf("%.12Lf\n", ans);
}
