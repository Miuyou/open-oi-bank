#include <bits/stdc++.h>
using namespace std;
int n, m, q, a[305][305], s[101][305][305];
void add(int x, int y, int c, int d)
{
    for (int i = x; i <= n; i += i & -i)
        for (int j = y; j <= m; j += j & -j)
            s[c][i][j] += d;
}
int get(int x, int y, int c)
{
    int z = 0;
    for (int i = x; i; i -= i & -i)
        for (int j = y; j; j -= j & -j)
            z += s[c][i][j];
    return z;
}
long long query(int x, int y, int l, int r, int c)
{
    return get(y, r, c) - get(y, l - 1, c) - get(x - 1, r, c) + get(x - 1, l - 1, c);
}
int main()
{
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[i][j];
            add(i, j, a[i][j], 1);
        }
    while (q--)
    {
        int t, x, y, l, r, u, v;
        cin >> t >> x >> y;
        if (t == 1)
        {
            cin >> u;
            add(x, y, a[x][y], -1);
            a[x][y] = u;
            add(x, y, u, 1);
        }
        else
        {
            cin >> l >> r >> u >> v;
            long long z = query(x, y, l, r, u);
            cout << (u == v ? z * (z - 1) / 2 : z * query(x, y, l, r, v)) << '\n';
        }
    }
}
