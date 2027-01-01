#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct Query
{
    int l, r, id, block;
    bool operator<(const Query &other) const
    {
        if (block != other.block)
            return block < other.block;
        if (block & 1)
            return r > other.r;
        return r < other.r;
    }
} ask[N];
int a[N];
long long cnt[N], sum[N], ans[N], cur;
long long gain(int i, bool left)
{
    int x = a[i];
    long long c = cnt[x], s = sum[x];
    long long all = left ? s - c * (i + 1) : c * (i - 1) - s;
    return all - c * (c - 1) / 2;
}
void add(int i, bool left)
{
    cur += gain(i, left);
    ++cnt[a[i]];
    sum[a[i]] += i;
}
void del(int i, bool left)
{
    --cnt[a[i]];
    sum[a[i]] -= i;
    cur -= gain(i, left);
}
int main()
{
    int n, q;
    cin >> n >> q;
    int b = max(1, (int)sqrt(n));
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= q; ++i)
    {
        auto &t = ask[i];
        scanf("%d%d", &t.l, &t.r);
        t.block = (t.l - 1) / b;
        t.id = i;
    }
    sort(ask + 1, ask + q + 1);
    int l = 1, r = 0;
    for (int i = 1; i <= q; ++i)
    {
        auto t = ask[i];
        while (l > t.l)
            add(--l, true);
        while (r < t.r)
            add(++r, false);
        while (l < t.l)
            del(l++, true);
        while (r > t.r)
            del(r--, false);
        ans[t.id] = cur;
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", ans[i]);
}
