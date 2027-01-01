#include <bits/stdc++.h>
using namespace std;
struct node
{
    int l, r, x;
    unsigned key;
    long long s;
};
deque<node> a(1);
int rt[50010];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
void up(int p)
{
    a[p].s = a[a[p].l].s + a[a[p].r].s + a[p].x;
}
int copy(int p)
{
    a.push_back(a[p]);
    return a.size() - 1;
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    p = copy(p);
    if (a[p].x <= k)
    {
        x = p;
        split(a[p].r, k, a[p].r, y);
    }
    else
    {
        y = p;
        split(a[p].l, k, x, a[p].l);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (a[x].key < a[y].key)
    {
        x = copy(x);
        a[x].r = merge(a[x].r, y);
        up(x);
        return x;
    }
    y = copy(y);
    a[y].l = merge(x, a[y].l);
    up(y);
    return y;
}
long long query(int p, int k)
{
    if (!p)
        return 0;
    if (a[p].x > k)
        return query(a[p].l, k);
    return a[a[p].l].s + a[p].x + query(a[p].r, k);
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int v, t, k, x, y;
        cin >> v >> t >> k;
        if (t == 3)
        {
            rt[i] = rt[v];
            cout << query(rt[i], k) << '\n';
        }
        else
        {
            split(rt[v], k, x, y);
            if (t == 1)
            {
                a.push_back({0, 0, k, (unsigned)rnd(), k});
                rt[i] = merge(merge(x, (int)a.size() - 1), y);
            }
            else
                rt[i] = y;
        }
    }
}
