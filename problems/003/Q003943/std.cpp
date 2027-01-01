#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long x, y, z;
    cin >> n >> x >> y >> z;
    long long a = y - z;
    long double ans = 0;
    for (int i = 1; i < n; ++i)
    {
        long long u, v, h;
        scanf("%lld%lld%lld", &u, &v, &h);
        long long b = v - h;
        long double w = u - x;
        if (a * b >= 0)
            ans += w * (abs(a) + abs(b)) / 2;
        else
            ans += w * (a * a + b * b) / (2 * (abs(a) + abs(b)));
        a = b;
        x = u;
    }
    printf("%.12Lf", ans);
}
