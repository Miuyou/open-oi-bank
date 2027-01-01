#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct Event
{
    int l, r, v, d, id;
    long long k;
} a[N], tmp[N];
int n, ans[N];
long long bit[N], sum[N];
bool high[N];
void add(int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
    {
        bit[i] += d;
        sum[i] += 1LL * x * d;
    }
}
void change(const Event &t, int d)
{
    add(t.l, d);
    add(t.r + 1, -d);
}
long long pre(int x)
{
    long long v = 0;
    for (int i = x; i; i -= i & -i)
        v += (x + 1) * bit[i] - sum[i];
    return v;
}
void solve(int l, int r, int x, int y)
{
    if (x > y)
        return;
    if (l == r)
    {
        for (int i = x; i <= y; ++i)
            if (a[i].id)
                ans[a[i].id] = l;
        return;
    }
    int mid = (l + r) / 2, sz = 0;
    for (int i = x; i <= y; ++i)
    {
        auto &t = a[i];
        if (!t.id)
        {
            high[i] = t.v > mid;
            if (high[i])
                change(t, t.d);
        }
        else
        {
            long long c = pre(t.r) - pre(t.l - 1);
            high[i] = t.k <= c;
            if (!high[i])
                t.k -= c;
        }
        sz += high[i];
    }
    int u = x, v = x + sz;
    for (int i = x; i <= y; ++i)
    {
        auto t = a[i];
        if (high[i])
        {
            if (!t.id)
                change(t, -t.d);
            tmp[u++] = t;
        }
        else
            tmp[v++] = t;
    }
    for (int i = x; i <= y; ++i)
        a[i] = tmp[i];
    solve(mid + 1, r, x, u - 1);
    solve(l, mid, u, y);
}
int main()
{
    int q, num = 0;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op;
        scanf("%d", &op);
        auto &t = a[i];
        if (op == 1)
        {
            scanf("%d%d%d", &t.l, &t.r, &t.v);
            t.d = 1;
        }
        else if (op == 2)
        {
            int j;
            scanf("%d", &j);
            t = a[j];
            t.d = -1;
        }
        else
        {
            scanf("%d%d%lld", &t.l, &t.r, &t.k);
            t.id = ++num;
        }
    }
    solve(1, n, 1, q);
    for (int i = 1; i <= num; ++i)
        printf("%d\n", ans[i]);
}
