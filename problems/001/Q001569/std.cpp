#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, x[N], y[N], v[N];
bool check(double t)
{
    double l = -2e6, r = 2e6, d = -2e6, u = 2e6;
    for (int i = 1; i <= n; ++i)
    {
        double s = v[i] * t;
        l = max(l, x[i] + y[i] - s);
        r = min(r, x[i] + y[i] + s);
        d = max(d, x[i] - y[i] - s);
        u = min(u, x[i] - y[i] + s);
    }
    return l <= r && d <= u;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &x[i], &y[i], &v[i]);
    double l = 0, r = 2e6;
    for (int i = 1; i <= 75; ++i)
    {
        double mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid;
    }
    printf("%.10f", r);
}
