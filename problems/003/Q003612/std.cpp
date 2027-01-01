#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
struct Event
{
    int x, y, v, id;
} a[N], tmp[N];
int m, tot, b[N];
long long bit[N], ans[N];
void put(int x, int y, int v, int id)
{
    a[++tot] = {x, y, v, id};
    b[tot] = y;
}
void add(int x, int v)
{
    for (int i = x; i <= m; i += i & -i)
        bit[i] += v;
}
long long query(int x)
{
    long long s = 0;
    for (int i = x; i; i -= i & -i)
        s += bit[i];
    return s;
}
void solve(int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    solve(l, mid);
    solve(mid + 1, r);
    int i = l;
    for (int j = mid + 1; j <= r; ++j)
    {
        if (!a[j].id)
            continue;
        while (i <= mid && a[i].x <= a[j].x)
        {
            if (!a[i].id)
                add(a[i].y, a[i].v);
            ++i;
        }
        ans[a[j].id] += query(a[j].y);
    }
    for (int k = l; k < i; ++k)
        if (!a[k].id)
            add(a[k].y, -a[k].v);
    i = l;
    int j = mid + 1;
    for (int k = l; k <= r; ++k)
    {
        if (j > r || (i <= mid && a[i].x <= a[j].x))
            tmp[k] = a[i++];
        else
            tmp[k] = a[j++];
    }
    for (int k = l; k <= r; ++k)
        a[k] = tmp[k];
}
int main()
{
    int q, cnt = 0;
    cin >> q;
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            int u, v, w;
            scanf("%d%d%d", &u, &v, &w);
            put(x, y, w, 0);
            put(u + 1, y, -w, 0);
            put(x, v + 1, -w, 0);
            put(u + 1, v + 1, w, 0);
        }
        else
            put(x, y, 0, ++cnt);
    }
    sort(b + 1, b + tot + 1);
    m = unique(b + 1, b + tot + 1) - b - 1;
    for (int i = 1; i <= tot; ++i)
        a[i].y = lower_bound(b + 1, b + m + 1, a[i].y) - b;
    solve(1, tot);
    for (int i = 1; i <= cnt; ++i)
        printf("%lld\n", ans[i]);
}
