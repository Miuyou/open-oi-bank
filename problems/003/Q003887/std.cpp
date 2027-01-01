#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int n, m;
char a[55][10];
map<int, int> f, g;
void add(int d[], int v)
{
    int id[10] = {}, cnt = 0, s = 0;
    for (int i = 0; i <= m; ++i)
    {
        int x = d[i];
        if (x && !id[x])
            id[x] = ++cnt;
        s |= id[x] << (3 * i);
    }
    g[s] = (g[s] + v) % mod;
}
int main()
{
    cin >> n >> m;
    int last = 0;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
            if (a[i][j] != '#')
                last = i * m + j;
    }
    f[0] = 1;
    for (int p = 0; p <= last; ++p)
    {
        int i = p / m, j = p % m;
        if (a[i][j] == '#')
            continue;
        g.clear();
        for (auto [s, v] : f)
        {
            int x = s >> (3 * j) & 7, y = s >> (3 * m) & 7;
            if (x && x == y)
                continue;
            int need = (a[i][j] == '.' ? 2 : 1) - (x != 0) - (y != 0);
            for (int r = 0; r <= 1; ++r)
            {
                int b = need - r;
                if (b < 0 || b > 1)
                    continue;
                if (r && (j + 1 == m || a[i][j + 1] == '#'))
                    continue;
                if (b && (i + 1 == n || a[i + 1][j] == '#'))
                    continue;
                int d[8] = {}, t = x ? x : (y ? y : m + 2);
                for (int z = 0; z <= m; ++z)
                {
                    d[z] = s >> (3 * z) & 7;
                    if (x && y && d[z] == y)
                        d[z] = x;
                }
                d[j] = b ? t : 0;
                d[m] = r ? t : 0;
                if (find(d, d + m + 1, t) == d + m + 1)
                {
                    if (p != last || *max_element(d, d + m + 1))
                        continue;
                }
                add(d, v);
            }
        }
        f.swap(g);
    }
    cout << f[0];
}
