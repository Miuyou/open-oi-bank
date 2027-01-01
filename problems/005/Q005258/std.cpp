#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int ls[N], rs[N], sz[N], a[N];
unsigned key[N];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
long long s[N];
void up(int p)
{
    int x = ls[p], y = rs[p];
    sz[p] = sz[x] + sz[y] + 1;
    s[p] = s[x] + a[p] + s[y];
}

void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }

    if (sz[ls[p]] >= k)
    {
        y = p;
        split(ls[p], k, x, ls[p]);
    }
    else
    {
        x = p;
        split(rs[p], k - sz[ls[p]] - 1, rs[p], y);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (key[x] < key[y])
    {
        rs[x] = merge(rs[x], y);
        up(x);
        return x;
    }
    ls[y] = merge(x, ls[y]);
    up(y);
    return y;
}

int main()
{
    int n, m, q, u = 0, v = 0;
    cin >> n >> m >> q;
    for (int i = 1; i <= n + m; ++i)
    {
        cin >> a[i];
        up(i);
        key[i] = rnd();
        if (i <= n)
            u = merge(u, i);
        else
            v = merge(v, i);
    }
    while (q--)
    {
        int l, r, x, y, b, c, d, e, f, g;
        cin >> l >> r >> x >> y;
        split(u, r, b, d);
        split(b, l - 1, b, c);
        split(v, y, e, g);
        split(e, x - 1, e, f);
        u = merge(merge(b, f), d);
        v = merge(merge(e, c), g);
        cout << s[u] << ' ' << s[v] << '\n';
    }
}
