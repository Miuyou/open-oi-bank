#include <bits/stdc++.h>
using namespace std;
const int inf = 1000000000;
int f[2][55][4005];
int main()
{
    int n, m, u = 0;
    cin >> n >> m;
    int len = n + m - 1, b = 20 * len;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            fill(f[u][j], f[u][j] + 2 * b + 1, inf);
            if (i == 1 && j == 1)
            {
                f[u][j][b + x] = x * x;
                continue;
            }
            for (int s = 0; s <= 2 * b; ++s)
            {
                if (s + x < 0 || s + x > 2 * b)
                    continue;
                int v = inf;
                if (i > 1)
                    v = min(v, f[u ^ 1][j][s]);
                if (j > 1)
                    v = min(v, f[u][j - 1][s]);
                if (v < inf)
                    f[u][j][s + x] = v + x * x;
            }
        }
        u ^= 1;
    }
    int ans = inf;
    for (int s = -b; s <= b; ++s)
    {
        int v = f[u ^ 1][m][s + b];
        if (v < inf)
            ans = min(ans, len * v - s * s);
    }
    cout << ans;
}
