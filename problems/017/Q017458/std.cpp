#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int f[30][N];
long long s[30][N], g[30][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[0][i] >> s[0][i];
        g[0][i] = max(0LL, -s[0][i]);
    }
    for (int j = 1; j < 30; ++j)
    {
        for (int i = 1; i <= n; ++i)
        {
            int y = f[j - 1][i];
            f[j][i] = f[j - 1][y];
            s[j][i] = s[j - 1][i] + s[j - 1][y];
            g[j][i] = max(g[j - 1][i], g[j - 1][y] - s[j - 1][i]);
        }
    }
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        long long sum = 0, ans = 0;
        for (int j = 0; j < 30; ++j)
        {
            if (!(k >> j & 1))
                continue;
            ans = max(ans, g[j][x] - sum);
            sum += s[j][x];
            x = f[j][x];
        }
        cout << ans << "\n";
    }
}
