#include <bits/stdc++.h>
using namespace std;
int a[35], w[35];
double f[4100], g[4100];
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    long long sum = 0;
    for (int j = 1; j <= m; ++j)
    {
        char s[15];
        cin >> w[j] >> s;
        sum += w[j];
        for (int i = 0; i < n; ++i)
        {
            if (s[i] == '1')
                a[j] |= 1 << i;
        }
    }
    int u = 1 << n;
    f[0] = 1;
    while (t--)
    {
        for (int i = 0; i < u; ++i)
            g[i] = 0;
        for (int i = 0; i < u; ++i)
        {
            double p = f[i] / sum;
            for (int j = 1; j <= m; ++j)
                g[i | a[j]] += p * w[j];
        }
        for (int i = 0; i < u; ++i)
            f[i] = g[i];
    }
    printf("%.12f\n", f[u - 1]);
}
