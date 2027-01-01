#include <bits/stdc++.h>
using namespace std;
const int N = 150 + 10;
const long long inf = 1LL << 60;
long long s[N], f[13][N][N];

int main()
{
    int m, h;
    cin >> m >> h;
    for (int i = 1; i <= m; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int l = 1; l <= m; ++l)
    {
        for (int r = l; r <= m; ++r)
            f[0][l][r] = inf;
    }
    for (int t = 1; t <= h; ++t)
    {
        for (int l = 1; l <= m; ++l)
        {
            for (int r = l; r <= m; ++r)
            {
                f[t][l][r] = inf;
                for (int p = l; p <= r; ++p)
                {
                    long long x = f[t - 1][l][p - 1], y = f[t - 1][p + 1][r];
                    if (x == inf || y == inf)
                        continue;
                    f[t][l][r] = min(f[t][l][r], x + y + s[r] - s[l - 1]);
                }
            }
        }
    }
    if (f[h][1][m] == inf)
        cout << -1;
    else
        cout << f[h][1][m];
}
