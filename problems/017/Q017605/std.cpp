#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
const int mod = 1000000007;
int l[2], r[2], g[4010][2];
long long s[4010][2], f[4010][2];
void update(long long &a, int &b, long long v, int w)
{
    if (v < a)
    {
        a = v;
        b = w;
    }
    else if (v == a)
        b = (b + w) % mod;
}
int main()
{
    int n, c;
    cin >> n >> c;
    for (int j = 0; j < 2; ++j)
        cin >> l[j] >> r[j];
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            cin >> s[i][j];
            s[i][j] += s[i - 1][j];
            f[i][j] = inf;
            for (int k = max(0, i - r[j]); k <= i - l[j]; ++k)
            {
                long long cost = s[i][j] - s[k][j];
                if (!k)
                {
                    update(f[i][j], g[i][j], cost, 1);
                    continue;
                }
                for (int u = 0; u < 2; ++u)
                    if (f[k][u] != inf)
                    {
                        update(f[i][j], g[i][j], f[k][u] + cost + (u == j ? 0 : c), g[k][u]);
                    }
            }
        }
    }
    update(f[n][0], g[n][0], f[n][1], g[n][1]);
    if (f[n][0] == inf)
        cout << "-1 0";
    else
        cout << f[n][0] << " " << g[n][0];
}
