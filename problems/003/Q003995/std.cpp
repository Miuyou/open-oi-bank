#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int a[N];
multiset<int> tr[N * 4];
void change(int p, int l, int r, int x, int v, bool init)
{
    if (!init)
        tr[p].erase(tr[p].find(a[x]));
    tr[p].insert(v);
    if (l == r)
        return;
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, v, init);
    else
        change(p * 2 + 1, mid + 1, r, x, v, init);
}
int first(int p, int l, int r, int x, int y, int u, int v)
{
    if (y < l || r < x)
        return 0;
    if (x <= l && r <= y)
    {
        auto it = tr[p].lower_bound(u);
        if (it == tr[p].end() || *it > v)
            return 0;
        if (l == r)
            return l;
    }
    int mid = (l + r) / 2;
    int t = first(p * 2, l, mid, x, y, u, v);
    if (t)
        return t;
    return first(p * 2 + 1, mid + 1, r, x, y, u, v);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        change(1, 1, n, i, a[i], true);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            change(1, 1, n, x, y, false);
            a[x] = y;
        }
        else
        {
            int u, v;
            scanf("%d%d", &u, &v);
            printf("%d\n", first(1, 1, n, x, y, u, v));
        }
    }
}
