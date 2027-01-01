#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[2][81][81][4], x[4], y[4];
map<pair<long long, long long>, int> w;
int main()
{
    int a, b, c, m, k;
    cin >> a >> b >> c >> m >> k;
    for (int i = 1; i <= 3; ++i)
        cin >> x[i] >> y[i];
    while (m--)
    {
        long long u, v;
        int z;
        cin >> u >> v >> z;
        w[{u, v}] = z;
    }
    int n = a + b + c;
    for (int t = 0; t <= n; ++t)
    {
        int l = t & 1;
        for (int i = 0; i <= a; ++i)
            for (int j = 0; j <= b; ++j)
                fill(f[l][i][j], f[l][i][j] + 4, -inf);
        if (!t)
        {
            f[l][0][0][0] = 0;
            continue;
        }
        for (int i = 0; i <= a; ++i)
        {
            for (int j = 0; j <= b; ++j)
            {
                int h = t - i - j;
                if (h < 0 || h > c)
                    continue;
                long long u = i * x[1] + j * x[2] + h * x[3], v = i * y[1] + j * y[2] + h * y[3];
                auto it = w.find({u, v});
                int z = it == w.end() ? 0 : it->second;
                for (int q = 1; q <= 3; ++q)
                {
                    if ((q == 1 && !i) || (q == 2 && !j) || (q == 3 && !h))
                        continue;
                    int r = i - (q == 1), s = j - (q == 2);
                    for (int p = 0; p <= 3; ++p)
                    {
                        long long val = f[l ^ 1][r][s][p];
                        if (val == -inf)
                            continue;
                        if (p && p != q)
                            val -= k;
                        f[l][i][j][q] = max(f[l][i][j][q], val + z);
                    }
                }
            }
        }
    }
    cout << *max_element(f[n & 1][a][b] + 1, f[n & 1][a][b] + 4);
}
