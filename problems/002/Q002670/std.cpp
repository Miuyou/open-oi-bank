#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], v[N], pri[N], sz[N], tag[N];
long long s[N];
void up(int p)
{
    sz[p] = sz[l[p]] + sz[r[p]] + 1;
    s[p] = s[l[p]] + s[r[p]] + v[p];
}
void add(int p, int d)
{
    if (!p)
        return;
    v[p] -= d;
    tag[p] += d;
    s[p] -= 1LL * sz[p] * d;
}
void down(int p)
{
    if (!tag[p])
        return;
    add(l[p], tag[p]);
    add(r[p], tag[p]);
    tag[p] = 0;
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    down(p);
    if (v[p] <= k)
    {
        x = p;
        split(r[p], k, r[p], y);
    }
    else
    {
        y = p;
        split(l[p], k, x, l[p]);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (pri[x] < pri[y])
    {
        down(x);
        r[x] = merge(r[x], y);
        up(x);
        return x;
    }
    down(y);
    l[y] = merge(x, l[y]);
    up(y);
    return y;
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
        int x, y;
        scanf("%d", &v[i]);
        up(i);
        split(root, v[i], x, y);
        root = merge(merge(x, i), y);
    }
    while (q--)
    {
        int op, x, y, a, b, c;
        scanf("%d%d%d", &op, &x, &y);
        split(root, y, a, c);
        split(a, x - 1, a, b);
        if (op == 1)
            add(b, 1);
        else
            printf("%d %lld\n", sz[b], s[b]);
        root = merge(merge(a, b), c);
    }
}
