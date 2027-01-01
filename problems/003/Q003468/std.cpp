#include <bits/stdc++.h>
using namespace std;
double f[205][205], g[205][205];
int main()
{
    int n, m, a, b;
    cin >> n >> m >> a >> b;
    if (a == b)
    {
        cout << 1;
        return 0;
    }
    double ans = 0;
    f[a][b] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int p, q;
        cin >> p >> q;
        double u[2] = {1 - p / 100.0, p / 100.0};
        double v[2] = {1 - q / 100.0, q / 100.0};
        for (int x = 1; x <= m; ++x)
            for (int y = 1; y <= m; ++y)
                g[x][y] = 0;
        for (int x = 1; x <= m; ++x)
        {
            for (int y = 1; y <= m; ++y)
            {
                if (!f[x][y])
                    continue;
                for (int j = 0; j < 2; ++j)
                {
                    int r = j ? min(x + 1, m) : max(x - 1, 1);
                    for (int k = 0; k < 2; ++k)
                    {
                        int s = k ? min(y + 1, m) : max(y - 1, 1);
                        double w = f[x][y] * u[j] * v[k];
                        if (r == s)
                            ans += w;
                        else
                            g[r][s] += w;
                    }
                }
            }
        }
        for (int x = 1; x <= m; ++x)
            for (int y = 1; y <= m; ++y)
                f[x][y] = g[x][y];
    }
    printf("%.12f\n", ans);
}
