#include <bits/stdc++.h>
using namespace std;
double f[3005], g[3005];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w, p;
        cin >> w >> p;
        double q = p / 100.0;
        for (int j = 0; j <= k; ++j)
            g[j] = 0;
        for (int j = 0; j <= k; ++j)
        {
            g[j] += f[j] * (1 - q);
            g[min(k, j + w)] += f[j] * q;
        }
        for (int j = 0; j <= k; ++j)
            f[j] = g[j];
    }
    printf("%.12f\n", f[k]);
}
