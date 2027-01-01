#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
const int M = 20000 + 10;
int x[M], y[M];
long long r[N], w[M], d[N];
int main()
{
    int n, m;
    long long p;
    cin >> n >> m >> p;
    for (int i = 1; i <= n; ++i)
        cin >> r[i];
    for (int i = 1; i <= m; ++i)
    {
        long long a;
        cin >> x[i] >> y[i] >> a;
        a += r[x[i]] - r[y[i]];
        w[i] = a > 0 ? (a + p - 1) / p : a / p;
    }
    for (int i = 1; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= m; ++j)
        {
            if (d[y[j]] >= d[x[j]] + w[j])
                continue;
            d[y[j]] = d[x[j]] + w[j];
            ok = false;
        }
        if (ok)
            break;
        if (i == n)
        {
            cout << -1;
            return 0;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = max(ans, d[i] * p + r[i]);
    cout << ans;
}
