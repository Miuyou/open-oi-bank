#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int p[N], w[N], c[N], f[N][80];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i] >> w[i] >> c[i];
        f[i][0] = 1;
    }
    long long ans = 0;
    for (int v = n; v > 1; --v)
    {
        int u = p[v];
        for (int j = 0; j < m; ++j)
        {
            int r = (j + w[v]) % m;
            ans += 1LL * f[v][j] * f[u][(c[u] - r + m) % m];
        }
        for (int j = 0; j < m; ++j)
            f[u][(j + w[v]) % m] += f[v][j];
    }
    cout << ans;
}
