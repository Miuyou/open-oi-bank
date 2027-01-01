#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N], rs[N], pri[N], sz[N], root;
using Key = pair<long long, int>;
Key key[N];
void up(int p)
{
    sz[p] = sz[ls[p]] + sz[rs[p]] + 1;
}
void split(int p, Key v, int &x, int &y)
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
int kth(int p, int k)
{
    while (true)
    {
        int c = sz[ls[p]];
        if (k == c + 1)
            return p;
        if (k <= c)
            p = ls[p];
        else
        {
            k -= c + 1;
            p = rs[p];
        }
    }
}
void insert(int u)
{
    int x, y;
    split(root, key[u], x, y);
    up(u);
    root = merge(merge(x, u), y);
}
int main()
{
    int n, q, s = 0;
    cin >> n >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + n + 1, 1);
    shuffle(pri + 1, pri + n + 1, rng);
    for (int i = 1; i <= n; ++i)
    {
        int v;
        scanf("%d", &v);
        key[i] = {-v, i};
        insert(i);
    }
    while (q--)
    {
        int op, z;
        scanf("%d%d", &op, &z);
        int u = (z + s) % n + 1;
        if (op == 3)
        {
            s = kth(root, u);
            printf("%d\n", s);
            continue;
        }
        int x, y, t;
        split(root, key[u], x, y);
        if (op == 2)
        {
            s = sz[x];
            root = merge(x, y);
            printf("%d\n", s);
        }
        else
        {
            int d;
            scanf("%d", &d);
            split(x, {key[u].first, u - 1}, x, t);
            root = merge(x, y);
            key[t].first -= d;
            insert(t);
        }
    }
}
