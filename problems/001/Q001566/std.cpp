#include <bits/stdc++.h>
using namespace std;
int n, x[200010], v[200010];
bool check(double t)
{
    double l = -1e6, r = 1e6;
    for (int i = 1; i <= n; ++i)
    {
        l = max(l, x[i] - v[i] * t);
        r = min(r, x[i] + v[i] * t);
    }
    return l <= r;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &x[i], &v[i]);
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
