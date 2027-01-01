#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int cnt[N], ls[N], rs[N], pri[N], sz[N], key[N], root;
void up(int p)
{
    sz[p] = sz[ls[p]] + sz[rs[p]] + cnt[p];
}
void split(int p, int v, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    if (key[p] <= v)
    {
        x = p;
        split(rs[p], v, rs[p], y);
    }
    else
    {
        y = p;
        split(ls[p], v, x, ls[p]);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (pri[x] < pri[y])
    {
        rs[x] = merge(rs[x], y);
        up(x);
        return x;
    }
    ls[y] = merge(x, ls[y]);
    up(y);
    return y;
}
int choose(int p, int k)
{
    if (!k)
        return 0;
    if (k >= sz[p])
        return sz[p];
    int done = 0;
    while (p)
    {
        int u = done + sz[rs[p]], v = u + cnt[p];
        if (k <= u)
            p = rs[p];
        else if (k > v)
        {
            done = v;
            p = ls[p];
        }
        else
            return k - u <= v - k ? u : v;
    }
    return done;
}
int main()
{
    int q, s = 0, tot = 0;
    cin >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + q + 1, 1);
    shuffle(pri + 1, pri + q + 1, rng);
    for (int i = 1; i <= q; ++i)
    {
        int t, z;
        scanf("%d%d", &t, &z);
        if (t == 3)
        {
            s = choose(root, (z + s) % (q + 1));
            printf("%d\n", s);
            continue;
        }
        int x = (z + s) % 1000000000 + 1, a, b, c;
        split(root, x, a, c);
        split(a, x - 1, a, b);
        if (t == 1)
        {
            if (!b)
            {
                b = ++tot;
                key[b] = x;
            }
            ++cnt[b];
        }
        else if (b)
        {
            --cnt[b];
            if (!cnt[b])
                b = 0;
        }
        if (b)
            up(b);
        root = merge(merge(a, b), c);
    }
}
