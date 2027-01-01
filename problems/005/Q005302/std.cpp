#include <bits/stdc++.h>
using namespace std;
struct node
{
    int l, r, v, n;
    unsigned key;
    bool rev;
};
deque<node> a(1);
int rt[20010];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
void up(int p)
{
    a[p].n = a[a[p].l].n + a[a[p].r].n + 1;
}
int copy(int p)
{
    if (!p)
        return 0;
    a.push_back(a[p]);
    return a.size() - 1;
}
int turn(int p)
{
    if (!p)
        return 0;
    p = copy(p);
    swap(a[p].l, a[p].r);
    a[p].rev ^= 1;
    return p;
}
int push(int p)
{
    p = copy(p);
    if (a[p].rev)
    {
        a[p].l = turn(a[p].l);
        a[p].r = turn(a[p].r);
        a[p].rev = 0;
    }
    return p;
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    p = push(p);
    int t = a[a[p].l].n;
    if (t >= k)
    {
        y = p;
        split(a[p].l, k, x, a[p].l);
    }
    else
    {
        x = p;
        split(a[p].r, k - t - 1, a[p].r, y);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (a[x].key < a[y].key)
    {
        x = push(x);
        a[x].r = merge(a[x].r, y);
        up(x);
        return x;
    }
    y = push(y);
    a[y].l = merge(x, a[y].l);
    up(y);
    return y;
}
int get(int p, int k, bool rev)
{
    int x = a[p].l, y = a[p].r;
    if (rev)
        swap(x, y);
    int t = a[x].n;
    if (k == t + 1)
        return a[p].v;
    if (k <= t)
        return get(x, k, rev ^ a[p].rev);
    return get(y, k - t - 1, rev ^ a[p].rev);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1, v; i <= n; ++i)
    {
        cin >> v;
        a.push_back({0, 0, v, 1, (unsigned)rnd(), 0});
        rt[0] = merge(rt[0], a.size() - 1);
    }
    for (int i = 1; i <= q; ++i)
    {
        int t, v, l, r, p, x, y, z;
        cin >> t >> v >> l >> r >> p;
        split(rt[v], r, x, z);
        split(x, l - 1, x, y);
        if (t == 1)
            y = turn(y);
        else
        {
            int u, w;
            split(y, a[y].n - p % a[y].n, u, w);
            y = merge(w, u);
        }
        rt[i] = merge(merge(x, y), z);
        cout << get(rt[i], p, 0) << '\n';
    }
}
