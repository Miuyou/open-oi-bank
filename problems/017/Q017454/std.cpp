#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int h[N], st[N], f[18][N];
long long g[18][N];
int main()
{
    int n, q, top = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    for (int i = n; i >= 1; --i)
    {
        while (top && h[st[top]] <= h[i])
            --top;
        f[0][i] = top ? st[top] : i;
        long long d = h[f[0][i]] - h[i];
        g[0][i] = d * d;
        st[++top] = i;
    }
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
        {
            int u = f[j - 1][i];
            f[j][i] = f[j - 1][u];
            g[j][i] = g[j - 1][i] + g[j - 1][u];
        }
    }
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        k = min(k, n);
        long long ans = 0;
        for (int j = 0; j < 18; ++j)
        {
            if (k >> j & 1)
            {
                ans += g[j][x];
                x = f[j][x];
            }
        }
        cout << x << " " << ans << "\n";
    }
}
