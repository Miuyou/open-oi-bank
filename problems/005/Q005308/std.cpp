#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int ls[N], rs[N], fa[N], sz[N], a[N];
long long s[N];
unsigned key[N];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
void up(int p)
{
    int x = ls[p], y = rs[p];
    sz[p] = sz[x] + sz[y] + 1;
    s[p] = s[x] + s[y] + a[p];
    if (x)
        fa[x] = p;
    if (y)
        fa[y] = p;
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
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    fa[p] = 0;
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
int root(int x)
{
    while (fa[x])
        x = fa[x];
    return x;
}
int pos(int x)
{
    int z = sz[ls[x]] + 1;
    while (fa[x])
    {
        int p = fa[x];
        if (rs[p] == x)
            z += sz[ls[p]] + 1;
        x = p;
    }
    return z;
}
int turn(int p)
{
    int x, y;
    split(root(p), pos(p) - 1, x, y);
    return merge(y, x);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n + q * 2; ++i)
    {
        if (i <= n)
            cin >> a[i];
        key[i] = rnd();
        up(i);
    }
    for (int i = 1; i <= q; ++i)
    {
        int t, x, y;
        cin >> t >> x;
        if (t == 1)
        {
            cin >> y;
            int p = n + i * 2;
            merge(merge(turn(x), p - 1), merge(turn(y), p));
        }
        else if (t == 2)
        {
            int p = n + x * 2, u, v, w;
            int rt = turn(p - 1);
            split(rt, 1, u, v);
            split(v, pos(p) - 1, u, w);
            split(w, 1, u, v);
        }
        else if (t == 3)
        {
            cin >> a[x];
            for (int j = x; j; j = fa[j])
                up(j);
        }
        else
            cout << s[root(x)] << '\n';
    }
}
