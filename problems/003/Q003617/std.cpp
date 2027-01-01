#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct Event
{
    int x, y, k, id;
} a[N * 3], tmp[N * 3];
int n, tot, b[N * 2], price[N], cnt[N];
bool leftPart[N * 3];
long long sum[N], ans[N];
void add(int x, int d, int v)
{
    for (int i = x; i <= n; i += i & -i)
    {
        cnt[i] += d;
        sum[i] += 1LL * d * v;
    }
}
int countPre(int x)
{
    int c = 0;
    for (int i = x; i; i -= i & -i)
        c += cnt[i];
    return c;
}
long long sumPre(int x)
{
    long long s = 0;
    for (int i = x; i; i -= i & -i)
        s += sum[i];
    return s;
}
void solve(int l, int r, int x, int y)
{
    if (x > y)
        return;
    if (l == r)
    {
        for (int i = x; i <= y; ++i)
        {
            if (a[i].id)
                ans[a[i].id] += 1LL * b[l] * a[i].k;
        }
        return;
    }
    int mid = (l + r) / 2, sz = 0;
    for (int i = x; i <= y; ++i)
    {
        auto &t = a[i];
        if (!t.id)
        {
            leftPart[i] = t.y <= b[mid];
            if (leftPart[i])
                add(t.x, t.k, t.y);
        }
        else
        {
            int c = countPre(t.y) - countPre(t.x - 1);
            leftPart[i] = t.k <= c;
            if (!leftPart[i])
            {
                ans[t.id] += sumPre(t.y) - sumPre(t.x - 1);
                t.k -= c;
            }
        }
        sz += leftPart[i];
    }
    int u = x, v = x + sz;
    for (int i = x; i <= y; ++i)
    {
        auto t = a[i];
        if (leftPart[i])
        {
            if (!t.id)
                add(t.x, -t.k, t.y);
            tmp[u++] = t;
        }
        else
            tmp[v++] = t;
    }
    for (int i = x; i <= y; ++i)
        a[i] = tmp[i];
    solve(l, mid, x, u - 1);
    solve(mid + 1, r, u, y);
}
int main()
{
    int q, m = 0, num = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &price[i]);
        b[++m] = price[i];
        a[++tot] = {i, price[i], 1, 0};
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            a[++tot] = {x, price[x], -1, 0};
            a[++tot] = {x, y, 1, 0};
            b[++m] = price[x] = y;
        }
        else
        {
            int k;
            scanf("%d", &k);
            a[++tot] = {x, y, k, ++num};
        }
    }
    sort(b + 1, b + m + 1);
    m = unique(b + 1, b + m + 1) - b - 1;
    solve(1, m, 1, tot);
    for (int i = 1; i <= num; ++i)
        printf("%lld\n", ans[i]);
}
