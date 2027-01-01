#include <bits/stdc++.h>
using namespace std;
double f[2005], g[2005];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    double ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        double q = p / 100.0;
        g[0] = 0;
        for (int j = 0; j < k; ++j)
        {
            g[0] += f[j] * (1 - q);
            if (j + 1 < k)
                g[j + 1] = f[j] * q;
            else
                ans += f[j] * q;
        }
        for (int j = 0; j < k; ++j)
            f[j] = g[j];
    }
    printf("%.12f\n", ans);
}
