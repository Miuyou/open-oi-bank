#include <bits/stdc++.h>
using namespace std;
const int N = 2410;
struct node
{
    int v, c;
} tr[N][N];
int n, m, a[610][610];
node merge(node x, node y)
{
    if (x.v == y.v)
        return {x.v, x.c + y.c};
    return x.v > y.v ? x : y;
}
void update(int p, int u, int l, int r, int x, int y, int v)
{
    if (l == r)
    {
        if (x)
            tr[p][u] = {y ? v : a[x][l], 1};
        else
            tr[p][u] = merge(tr[p * 2][u], tr[p * 2 + 1][u]);
        return;
    }
    int mid = (l + r) / 2;
    if (!y || y <= mid)
        update(p, u * 2, l, mid, x, y, v);
    if (!y || y > mid)
        update(p, u * 2 + 1, mid + 1, r, x, y, v);
    tr[p][u] = merge(tr[p][u * 2], tr[p][u * 2 + 1]);
}
void change(int p, int l, int r, int x, int y, int v)
{
    int mid = (l + r) / 2;
    if (l < r)
    {
        if (!x || x <= mid)
            change(p * 2, l, mid, x, y, v);
        if (!x || x > mid)
            change(p * 2 + 1, mid + 1, r, x, y, v);
    }
    update(p, 1, 1, m, l == r ? l : 0, y, v);
}
node get(int p, int u, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[p][u];
    int mid = (l + r) / 2;
    node z = {0, 0};
    if (x <= mid)
        z = get(p, u * 2, l, mid, x, y);
    if (y > mid)
        z = merge(z, get(p, u * 2 + 1, mid + 1, r, x, y));
    return z;
}
node query(int p, int l, int r, int x, int y, int L, int R)
{
    if (x <= l && r <= y)
        return get(p, 1, 1, m, L, R);
    int mid = (l + r) / 2;
    node z = {0, 0};
    if (x <= mid)
        z = query(p * 2, l, mid, x, y, L, R);
    if (y > mid)
        z = merge(z, query(p * 2 + 1, mid + 1, r, x, y, L, R));
    return z;
}
int main()
{
    int q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    change(1, 1, n, 0, 0, 0);
    while (q--)
    {
        int t, x, y, z, d;
        cin >> t >> x >> y >> z;
        if (t == 1)
            change(1, 1, n, x, y, z);
        else
        {
            cin >> d;
            node u = query(1, 1, n, x, y, z, d);
            cout << u.v << ' ' << u.c << '\n';
        }
    }
}
