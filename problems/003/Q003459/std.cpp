#include <bits/stdc++.h>
using namespace std;
long long w[3005];
double f[3005], g[3005];
int main()
{
    int n, t, s, x;
    cin >> n >> t >> s >> x;
    long long sum = 0;
    for (int i = 1; i < n; ++i)
    {
        cin >> w[i];
        sum += w[i];
    }
    f[s] = 1;
    while (t--)
    {
        for (int i = 1; i <= n; ++i)
            g[i] = 0;
        for (int i = 1; i <= n; ++i)
        {
            double p = f[i] / sum;
            g[i - 1] += p * w[i - 1];
            g[i + 1] += p * w[i];
            g[i] += p * (sum - w[i - 1] - w[i]);
        }
        for (int i = 1; i <= n; ++i)
            f[i] = g[i];
    }
    printf("%.12f\n", f[x]);
}
