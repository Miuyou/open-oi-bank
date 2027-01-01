#include <bits/stdc++.h>
using namespace std;
double f[2005], g[2005];
int main()
{
    long long r, b, d;
    int n, k;
    cin >> r >> b >> d >> n >> k;
    f[0] = 1;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j <= k; ++j)
            g[j] = 0;
        for (int j = 0; j <= k && j <= i; ++j)
        {
            double q = 1.0 * (r + j * d) / (r + b + i * d);
            g[j] += f[j] * (1 - q);
            if (j < k)
                g[j + 1] += f[j] * q;
        }
        for (int j = 0; j <= k; ++j)
            f[j] = g[j];
    }
    printf("%.12f\n", f[k]);
}
