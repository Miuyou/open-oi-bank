#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], sz[N], pri[N];
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    if (k <= sz[l[p]])
    {
        y = p;
        split(l[p], k, x, l[p]);
    }
    else
    {
        x = p;
        split(r[p], k - sz[l[p]] - 1, r[p], y);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (pri[x] < pri[y])
    {
        r[x] = merge(r[x], y);
        up(x);
        return x;
    }
    l[y] = merge(x, l[y]);
    up(y);
    return y;
}
int cnt;
void print(int p)
{
    if (!p)
        return;
    print(l[p]);
    if (cnt++)
        putchar(' ');
    printf("%d", p);
    print(r[p]);
}
int main()
{
    int n, q, root = 0;
    cin >> n >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + n + 1, 1);
    shuffle(pri + 1, pri + n + 1, rng);
    for (int i = 1; i <= n; ++i)
    {
        sz[i] = 1;
        root = merge(root, i);
    }
    while (q--)
    {
        int a, b, p, x, y, z;
        scanf("%d%d%d", &a, &b, &p);
        if (a - 1 <= p && p <= b)
            continue;
        split(root, a - 1, x, y);
        split(y, b - a + 1, y, z);
        if (p > b)
            p -= b - a + 1;
        root = merge(x, z);
        split(root, p, x, z);
        root = merge(merge(x, y), z);
    }
    print(root);
}
