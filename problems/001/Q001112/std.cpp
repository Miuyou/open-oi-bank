#include <bits/stdc++.h>
using namespace std;
int main()
{
    double a, b, l, r;
    cin >> a >> b >> l >> r;
    if (a == 0 && b == 0)
    {
        cout << 0;
        return 0;
    }
    double pi = acos(-1.0);
    l = l * pi / 180;
    r = r * pi / 180;
    double ans = max(a * cos(l) + b * sin(l), a * cos(r) + b * sin(r));
    double t = atan2(b, a);
    if (t < 0)
        t += 2 * pi;
    if (l <= t && t <= r)
        ans = sqrt(a * a + b * b);
    printf("%.12f\n", ans);
}
