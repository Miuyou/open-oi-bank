#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
int a[N], n, t, id;
set<pair<int, int>> v[N * 4];
void add(int p, int l, int r, int i, int x)
{
    v[p].erase({a[i], i});
    v[p].insert({x, i});
    if (l == r)
        return;
    int m = (l + r) / 2;
    if (i <= m)
        add(p * 2, l, m, i, x);
    else
        add(p * 2 + 1, m + 1, r, i, x);
}
void check(int i)
{
    if (!id || make_tuple(abs(a[i] - t), a[i], i) < make_tuple(abs(a[id] - t), a[id], id))
        id = i;
}
void query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
    {
        auto it = v[p].lower_bound({t, 0});
        if (it != v[p].end())
            check(it->second);
        if (it != v[p].begin())
        {
            int w = prev(it)->first;
            check(v[p].lower_bound({w, 0})->second);
        }
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        query(p * 2, l, m, x, y);
    if (y > m)
        query(p * 2 + 1, m + 1, r, x, y);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(1, 1, n, i, a[i]);
    }
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
        {
            add(1, 1, n, x, y);
            a[x] = y;
        }
        else
        {
            cin >> t;
            id = 0;
            query(1, 1, n, x, y);
            cout << a[id] << ' ' << id << '\n';
        }
    }
}
