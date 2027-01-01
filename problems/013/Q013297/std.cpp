#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 405;
int n, k;
ll a[N], b[N], w[N], sum[N], f[2][N][N][2];
ll need(int i, ll x)
{
    return a[i] + max(0LL, x - b[i]);
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 0; i <= n; ++i)
    {
        cin >> w[i];
        sum[i + 1] = sum[i] + w[i];
    }
    for (int len = 1; len <= n; ++len)
    {
        int u = len & 1, v = u ^ 1;
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            ll d = sum[l - 1] + sum[n + 1] - sum[r + 1];
            for (int t = 0; t <= k; ++t)
            {
                ll x = w[l - 1] + need(l, f[v][l + 1][t][0]);
                ll y = w[r] + need(r, f[v][l][t][1]);
                if (t)
                {
                    x = min(x, d + w[r] + need(r, f[v][l][t - 1][1]));
                    y = min(y, d + w[l - 1] + need(l, f[v][l + 1][t - 1][0]));
                }
                f[u][l][t][0] = x;
                f[u][l][t][1] = y;
            }
        }
    }
    cout << min(f[n & 1][1][k][0], f[n & 1][1][k][1]) << "\n";
}
