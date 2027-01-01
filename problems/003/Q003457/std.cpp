#include <bits/stdc++.h>
using namespace std;
double f[3005], g[3005];
int main()
{
    int n, t, s, x;
    cin >> n >> t >> s >> x;
    f[s] = 1;
    while (t--)
    {
        int d, p;
        cin >> d >> p;
        d %= n;
        double q = p / 100.0;
        for (int j = 0; j < n; ++j)
            g[j] = 0;
        for (int j = 0; j < n; ++j)
        {
            g[(j + d) % n] += f[j] * q;
            g[(j - d + n) % n] += f[j] * (1 - q);
        }
        for (int j = 0; j < n; ++j)
            f[j] = g[j];
    }
    printf("%.12f\n", f[x]);
}
