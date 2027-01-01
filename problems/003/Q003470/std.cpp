#include <bits/stdc++.h>
using namespace std;
int a[505], p[505], b[505], q[505];
double f[5005], g[5005];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> p[i] >> b[i] >> q[i];
    f[0] = 1;
    for (int i = n; i >= 1; --i)
    {
        for (int j = 0; j <= k; ++j)
        {
            double x = p[i] / 100.0, y = q[i] / 100.0;
            double u = x * f[max(0, j - a[i])] + (1 - x) * f[j];
            double v = y * f[max(0, j - b[i])] + (1 - y) * f[j];
            g[j] = max(u, v);
        }
        for (int j = 0; j <= k; ++j)
            f[j] = g[j];
    }
    printf("%.12f\n", f[k]);
}
