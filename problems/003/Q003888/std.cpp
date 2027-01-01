#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int n, m;
char a[105][10];
map<int, int> f, g;
void add(int d[], int v)
{
    int id[8] = {}, cnt = 0, s = 0;
    for (int i = 0; i <= m; ++i)
    {
        int x = d[i] & 7;
        if (x && !id[x])
            id[x] = ++cnt;
        s |= (id[x] | (d[i] & 8)) << (4 * i);
    }
    g[s] = (g[s] + v) % mod;
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    f[0] = 1;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] == '#')
                continue;
            g.clear();
            for (auto [s, v] : f)
            {
                int x = s >> (4 * j) & 15, y = s >> (4 * m) & 15;
                int mark = (a[i][j] == 'R') + (x >> 3) + (x == y ? 0 : y >> 3);
                if (mark > 1 || (x && x == y && !mark))
                    continue;
                int need = 2 - (x != 0) - (y != 0);
                int t = ((x ? x : (y ? y : 7)) & 7) | (mark << 3);
                for (int r = 0; r <= 1; ++r)
                {
                    int b = need - r;
                    if (b < 0 || b > 1)
                        continue;
                    if (r && (j + 1 == m || a[i][j + 1] == '#'))
                        continue;
                    if (b && (i + 1 == n || a[i + 1][j] == '#'))
                        continue;
                    int d[8] = {};
                    for (int z = 0; z <= m; ++z)
                    {
                        d[z] = s >> (4 * z) & 15;
                        if (d[z] && (d[z] == x || d[z] == y))
                            d[z] = t;
                    }
                    d[j] = b ? t : 0;
                    d[m] = r ? t : 0;
                    add(d, v);
                }
            }
            f.swap(g);
        }
    }
    cout << f[0];
}
