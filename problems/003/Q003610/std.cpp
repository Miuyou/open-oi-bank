#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Point
{
    int x, y, z, id;
    bool operator<(const Point &v) const
    {
        return tie(x, y, z) < tie(v.x, v.y, v.z);
    }
} a[N];
int n, group[N], cnt[N], y[N], z[N], id[N], tmp[N], bit[N], ans[N];
void add(int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
        bit[i] += d;
}
int query(int x)
{
    int s = 0;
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
        int v = id[j];
        while (i <= mid && y[id[i]] <= y[v])
        {
            int u = id[i++];
            add(z[u], cnt[u]);
        }
        ans[v] += query(z[v]);
    }
    for (int j = l; j < i; ++j)
        add(z[id[j]], -cnt[id[j]]);
    i = l;
    int j = mid + 1;
    for (int k = l; k <= r; ++k)
    {
        if (j > r || (i <= mid && y[id[i]] <= y[id[j]]))
            tmp[k] = id[i++];
        else
            tmp[k] = id[j++];
    }
    for (int k = l; k <= r; ++k)
        id[k] = tmp[k];
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%d", &a[i].x, &a[i].y, &a[i].z);
        a[i].id = i;
    }
    sort(a + 1, a + n + 1);
    int m = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i == 1 || a[i - 1] < a[i])
        {
            ++m;
            y[m] = a[i].y;
            z[m] = a[i].z;
            id[m] = m;
        }
        group[a[i].id] = m;
        ++cnt[m];
    }
    solve(1, m);
    for (int i = 1; i <= n; ++i)
        printf("%d\n", ans[group[i]]);
}
