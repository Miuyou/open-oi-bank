#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N], rs[N], pri[N], sz[N], key[N], root;
void up(int p)
{
    sz[p] = sz[ls[p]] + sz[rs[p]] + 1;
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
int main()
{
    int q, tot = 0, s = 0;
    cin >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + q + 1, 1);
    shuffle(pri + 1, pri + q + 1, rng);
    while (q--)
    {
        int op, z;
        scanf("%d%d", &op, &z);
        int x = (z + s) % 1000000000 + 1;
        int a, b, c;
        if (op == 2)
        {
            long long k;
            scanf("%lld", &k);
            if (!root)
            {
                s = 0;
                printf("0\n");
                continue;
            }
            split(root, x - 1, a, b);
            int pos = sz[a];
            root = merge(a, b);
            int rank = (pos + k - 1) % sz[root] + 1;
            x = key[kth(root, rank)];
            s = x;
            printf("%d\n", s);
        }
        split(root, x, a, c);
        split(a, x - 1, a, b);
        if (b)
            b = 0;
        else
        {
            b = ++tot;
            key[b] = x;
            up(b);
        }
        root = merge(merge(a, b), c);
    }
}
