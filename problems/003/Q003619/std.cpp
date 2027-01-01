#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct Rain
{
    int l, r, d;
} a[N];
int n, w[N], id[N], tmp[N], ans[N];
vector<int> pos[N];
long long bit[N], need[N];
void add(int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
        bit[i] += d;
}
void change(int i, int sign)
{
    add(a[i].l, a[i].d * sign);
    add(a[i].r + 1, -a[i].d * sign);
}
long long query(int x)
{
    long long s = 0;
    for (int i = x; i; i -= i & -i)
        s += bit[i];
    return s;
}
void solve(int l, int r, int x, int y)
{
    if (x > y)
        return;
    if (l == r)
    {
        for (int i = x; i <= y; ++i)
            ans[id[i]] = l;
        return;
    }
    int mid = (l + r) / 2;
    for (int i = l; i <= mid; ++i)
        change(i, 1);
    int u = x, v = y;
    for (int i = x; i <= y; ++i)
    {
        int j = id[i];
        long long left = need[j];
        for (int p : pos[j])
        {
            left -= query(p) * w[p];
            if (left <= 0)
                break;
        }
        if (left <= 0)
            tmp[u++] = j;
        else
        {
            need[j] = left;
            tmp[v--] = j;
        }
    }
    for (int i = l; i <= mid; ++i)
        change(i, -1);
    for (int i = x; i <= y; ++i)
        id[i] = tmp[i];
    solve(l, mid, x, u - 1);
    solve(mid + 1, r, u, y);
}
int main()
{
    int m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        scanf("%d", &c);
        pos[c].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%lld", &need[i]);
        id[i] = i;
    }
    for (int i = 1; i <= q; ++i)
        scanf("%d%d%d", &a[i].l, &a[i].r, &a[i].d);
    solve(1, q + 1, 1, m);
    for (int i = 1; i <= m; ++i)
        printf("%d\n", ans[i] <= q ? ans[i] : -1);
}
