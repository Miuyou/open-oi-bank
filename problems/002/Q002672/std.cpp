#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    int l, r, d;
    long long ways;
} t[N];
int l[N], r[N], pri[N], key[N], cnt[N], tot;
node join(node a, node b)
{
    int x = b.l - a.r;
    int d = min(x, min(a.d, b.d));
    long long s = x == d;
    if (a.d == d)
        s += a.ways;
    if (b.d == d)
        s += b.ways;
    return {a.l, b.r, d, s};
}
void up(int p)
{
    long long c = cnt[p];
    t[p] = {key[p], key[p], c > 1 ? 0 : INT_MAX, c * (c - 1) / 2};
    if (l[p])
        t[p] = join(t[l[p]], t[p]);
    if (r[p])
        t[p] = join(t[p], t[r[p]]);
}
void split(int p, int x, int &a, int &b)
{
    if (!p)
    {
        a = b = 0;
        return;
    }
    if (key[p] <= x)
    {
        a = p;
        split(r[p], x, r[p], b);
    }
    else
    {
        b = p;
        split(l[p], x, a, l[p]);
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
int main()
{
    int q, root = 0;
    cin >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + q + 1, 1);
    shuffle(pri + 1, pri + q + 1, rng);
    while (q--)
    {
        int op, x, y, a, b, c;
        scanf("%d%d", &op, &x);
        y = x;
        if (op == 3)
            scanf("%d", &y);
        split(root, y, a, c);
        split(a, x - 1, a, b);
        if (op == 1)
        {
            if (!b)
            {
                b = ++tot;
                key[b] = x;
            }
            cnt[b]++;
            up(b);
        }
        else if (op == 2)
        {
            if (b && !--cnt[b])
                b = 0;
            if (b)
                up(b);
        }
        else
        {
            if (!b || !t[b].ways)
                puts("-1 0");
            else
                printf("%d %lld\n", t[b].d, t[b].ways);
        }
        root = merge(merge(a, b), c);
    }
}
