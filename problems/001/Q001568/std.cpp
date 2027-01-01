#include <bits/stdc++.h>
using namespace std;
int n, len, x[100010], y[100010];
bool check(double r)
{
    double l = 0, h = len;
    for (int i = 1; i <= n; ++i)
    {
        if (abs(y[i]) > r)
            return false;
        double d = sqrt((r - y[i]) * (r + y[i]));
        l = max(l, x[i] - d);
        h = min(h, x[i] + d);
        if (l > h)
            return false;
    }
    return true;
}
int main()
{
    cin >> n >> len;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &x[i], &y[i]);
    double l = 0, r = 2e6;
    for (int i = 1; i <= 70; ++i)
    {
        double mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid;
    }
    printf("%.10f", r);
}
