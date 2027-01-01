#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const long long inf = 1LL << 60;
int a[N][N], x[N], y[N];
long long f[2][N][2], r[N], c[N];
void work(int n, int m, bool rev)
{
    f[1][0][0] = f[1][1][1] = 0;
    f[1][0][1] = f[1][1][0] = inf;
    for (int i = 2; i <= n; ++i)
    {
        int t = i % 2;
        long long w[2][2] = {};
        for (int u = 0; u < 2; ++u)
            for (int v = 0; v < 2; ++v)
                for (int j = 1; j <= m; ++j)
                {
                    long long d = rev ? a[j][i] + v * y[i] - a[j][i - 1] - u * y[i - 1] : a[i][j] + v * x[i] - a[i - 1][j] - u * x[i - 1];
                    w[u][v] += d * d;
                }
        for (int j = 0; j <= i; ++j)
        {
            for (int v = 0; v < 2; ++v)
            {
                f[t][j][v] = inf;
                if (j < v || j - v >= i)
                    continue;
                for (int u = 0; u < 2; ++u)
                    f[t][j][v] = min(f[t][j][v], f[1 - t][j - v][u] + w[u][v]);
            }
        }
    }
    for (int j = 0; j <= n; ++j)
    {
        long long v = min(f[n % 2][j][0], f[n % 2][j][1]);
        if (rev)
            c[j] = v;
        else
            r[j] = v;
    }
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 1; i <= m; ++i)
        cin >> y[i];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    work(n, m, 0);
    work(m, n, 1);
    long long ans = inf;
    for (int j = max(0, k - m); j <= min(k, n); ++j)
        ans = min(ans, r[j] + c[k - j]);
    cout << ans;
}
