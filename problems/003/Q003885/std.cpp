#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int n, m, k;
char a[55][10];
map<int, int> f, g;
void add(int d[], int t, int v)
{
    if (t > k)
        return;
    int id[9] = {}, cnt = 0, s = t << 18;
    for (int j = 0; j < m; ++j)
    {
        int x = d[j];
        if (x && !id[x])
            id[x] = ++cnt;
        s |= id[x] << (3 * j);
    }
    g[s] = (g[s] + v) % mod;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int j = 0; j < m; ++j)
        a[n][j] = '.';
    f[0] = 1;
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            g.clear();
            for (auto [s, v] : f)
            {
                int d[7] = {}, t = s >> 18;
                for (int z = 0; z < m; ++z)
                    d[z] = s >> (3 * z) & 7;
                int x = d[j], y = j ? d[j - 1] : 0;
                if (a[i][j] != '#')
                {
                    d[j] = 0;
                    int end = x && find(d, d + m, x) == d + m;
                    add(d, t + end, v);
                }
                if (a[i][j] != '.')
                {
                    d[j] = x ? x : (y ? y : m + 1);
                    if (x && y)
                    {
                        for (int z = 0; z < m; ++z)
                            if (d[z] == y)
                                d[z] = x;
                    }
                    add(d, t, v);
                }
            }
            f.swap(g);
        }
    }
    cout << f[k << 18];
}
