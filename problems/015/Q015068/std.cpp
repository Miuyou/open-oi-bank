#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
long long s[N][N];
int f[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            cin >> s[i][j];
            s[i][j] += s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
        }
    int l = 1, r = n, u = 1, v = m;
    long long d = 0;
    while (q--)
    {
        int x, y, h, w;
        long long b;
        cin >> x >> y >> h >> w >> b;
        b -= s[h][w] - s[x - 1][w] - s[h][y - 1] + s[x - 1][y - 1];
        if (b)
        {
            if (d && d != b)
            {
                cout << "0 0 0";
                return 0;
            }
            d = b;
            l = max(l, x);
            r = min(r, h);
            u = max(u, y);
            v = min(v, w);
        }
        else
        {
            ++f[x][y];
            --f[h + 1][y];
            --f[x][w + 1];
            ++f[h + 1][w + 1];
        }
    }
    int cnt = 0, a = 0, b = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            f[i][j] += f[i - 1][j] + f[i][j - 1] - f[i - 1][j - 1];
            if (i < l || i > r || j < u || j > v || f[i][j])
                continue;
            if (!cnt)
            {
                a = i;
                b = j;
            }
            ++cnt;
        }
    cout << cnt << " " << a << " " << b;
}
