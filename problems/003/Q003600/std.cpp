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
int a[N], cnt[N], k;
long long cur;
pair<long long, long long> ans[N];
void add(int x)
{
    if (k - x >= 0 && k - x < N)
        cur += cnt[k - x];
    ++cnt[x];
}
void del(int x)
{
    --cnt[x];
    if (k - x >= 0 && k - x < N)
        cur -= cnt[k - x];
}
int main()
{
    int n, q;
    cin >> n >> q >> k;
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
            add(a[--l]);
        while (r < t.r)
            add(a[++r]);
        while (l < t.l)
            del(a[l++]);
        while (r > t.r)
            del(a[r--]);
        long long m = r - l + 1, d = max(1LL, m * (m - 1) / 2);
        long long g = gcd(cur, d);
        ans[t.id] = {cur / g, d / g};
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld/%lld\n", ans[i].first, ans[i].second);
}
