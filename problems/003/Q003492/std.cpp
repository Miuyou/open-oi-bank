#include <bits/stdc++.h>
using namespace std;
int d[35], w[35];
long double f[2005], g[2005];
int main()
{
    int t, m;
    cin >> t >> m;
    long double s = 0, sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        cin >> d[i] >> w[i];
        sum += w[i];
        if (d[i])
            s += w[i];
    }
    for (int j = 1; j <= t; ++j)
    {
        long double z = 0;
        for (int i = 1; i <= m; ++i)
        {
            if (d[i])
                z += w[i] * f[max(0, j - d[i])] / s;
        }
        f[j] = sum / s + z;
        g[j] = sum * (sum - s) / (s * s);
        for (int i = 1; i <= m; ++i)
        {
            if (!d[i])
                continue;
            int k = max(0, j - d[i]);
            long double x = f[k] - z;
            g[j] += w[i] * (g[k] + x * x) / s;
        }
    }
    printf("%.12Lf %.12Lf\n", f[t], g[t]);
}
