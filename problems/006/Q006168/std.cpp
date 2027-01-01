#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], cnt, m, mu[N], vis[N];
void init()
{
    mu[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!vis[i])
        {
            p[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            vis[t] = 1;
            if (i % p[j] == 0)
                break;
            mu[t] = -mu[i];
        }
    }
}
int q, x[N], y[N];
void read()
{
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> x[i] >> y[i];
        m = max({m, x[i], y[i]});
    }
    init();
}
int f[N];
int main()
{
    read();
    for (int i = 1; i <= cnt; ++i)
        for (int j = 1; j <= m / p[i]; ++j)
            f[p[i] * j] += mu[j];
    for (int i = 1; i <= m; ++i)
        f[i] += f[i - 1];
    for (int t = 1; t <= q; ++t)
    {
        int a = x[t], b = y[t];
        long long ans = 0;
        for (int i = 1, j; i <= min(a, b); i = j + 1)
        {
            j = min(a / (a / i), b / (b / i));
            ans += 1LL * (f[j] - f[i - 1]) * (a / i) * (b / i);
        }
        cout << ans << "\n";
    }
}
