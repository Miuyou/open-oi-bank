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
long long s[N], bval[N * 3], ans[N], cur, k;
int a[N], low[N], high[N], cnt[N * 3];
void add(int i, int match)
{
    cur += cnt[match];
    ++cnt[a[i]];
}
void del(int i, int match)
{
    --cnt[a[i]];
    cur -= cnt[match];
}
int main()
{
    int n, q;
    cin >> n >> q >> k;
    int b = max(1, (int)sqrt(n));
    int m = 0;
    for (int i = 1; i <= n + 1; ++i)
    {
        if (i > 1)
        {
            int x;
            scanf("%d", &x);
            s[i] = s[i - 1] + x;
        }
        bval[++m] = s[i];
        bval[++m] = s[i] - k;
        bval[++m] = s[i] + k;
    }
    sort(bval + 1, bval + m + 1);
    m = unique(bval + 1, bval + m + 1) - bval - 1;
    for (int i = 1; i <= n + 1; ++i)
    {
        a[i] = lower_bound(bval + 1, bval + m + 1, s[i]) - bval;
        low[i] = lower_bound(bval + 1, bval + m + 1, s[i] - k) - bval;
        high[i] = lower_bound(bval + 1, bval + m + 1, s[i] + k) - bval;
    }
    for (int i = 1; i <= q; ++i)
    {
        auto &t = ask[i];
        scanf("%d%d", &t.l, &t.r);
        ++t.r;
        t.block = (t.l - 1) / b;
        t.id = i;
    }
    sort(ask + 1, ask + q + 1);
    int l = 1, r = 0;
    for (int i = 1; i <= q; ++i)
    {
        auto t = ask[i];
        while (l > t.l)
        {
            --l;
            add(l, high[l]);
        }
        while (r < t.r)
        {
            ++r;
            add(r, low[r]);
        }
        while (l < t.l)
        {
            del(l, high[l]);
            ++l;
        }
        while (r > t.r)
        {
            del(r, low[r]);
            --r;
        }
        ans[t.id] = cur;
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", ans[i]);
}
