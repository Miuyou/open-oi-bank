#include <bits/stdc++.h>
using namespace std;
const int N = 95;
long long f[N][N], g[N][N], a[N], b[N];
int q[N];
void slide(int n, int k, long long x[], long long y[])
{
    int l = 0, r = 0, p = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (p < n && p < i + k)
        {
            ++p;
            while (l < r && x[q[r - 1]] <= x[p])
                --r;
            q[r++] = p;
        }
        while (q[l] < i - k)
            ++l;
        y[i] = x[q[l]];
    }
}
int main()
{
    int n, m, t, h, w;
    cin >> n >> m >> t >> h >> w;
    while (t--)
    {
        for (int i = 1; i <= n; ++i)
            slide(m, w, f[i], g[i]);
        for (int j = 1; j <= m; ++j)
        {
            for (int i = 1; i <= n; ++i)
                a[i] = g[i][j];
            slide(n, h, a, b);
            for (int i = 1; i <= n; ++i)
                f[i][j] = b[i];
        }
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= m; ++j)
            {
                int x;
                cin >> x;
                f[i][j] += x;
            }
        }
    }
    long long ans = f[1][1];
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            ans = max(ans, f[i][j]);
    }
    cout << ans;
}
