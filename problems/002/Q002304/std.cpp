#include <bits/stdc++.h>
using namespace std;
const int N = 1005;
const long long inf = 1LL << 60;
long long f[2][N], g[2][N];
int main()
{
    int n, k, c;
    cin >> n >> k >> c;
    int u = 0;
    fill(f[0] + 1, f[0] + k + 1, -inf);
    fill(g[0], g[0] + k + 1, -inf);
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        for (int j = 0; j <= k; ++j)
        {
            f[u ^ 1][j] = f[u][j];
            g[u ^ 1][j] = g[u][j];
            if (f[u][j] != -inf)
                g[u ^ 1][j] = max(g[u ^ 1][j], f[u][j] - a);
            if (j && g[u][j - 1] != -inf)
                f[u ^ 1][j] = max(f[u ^ 1][j], g[u][j - 1] + b);
            if (g[u ^ 1][j] != -inf)
                g[u ^ 1][j] -= c;
        }
        u ^= 1;
    }
    if (2 * k > n)
        cout << "Impossible";
    else
        cout << f[u][k];
}
