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
        return r < other.r;
    }
} ask[N];
int a[N], cnt[N], w[N];
using Result = pair<long long, int>;
Result ans[N];
void add(int x, Result &best)
{
    ++cnt[x];
    best = max(best, Result{1LL * cnt[x] * w[x], -x});
}
int main()
{
    int n, q;
    cin >> n >> q;
    int b = sqrt(n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    int m = 0;
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        if ((l - 1) / b == (r - 1) / b)
        {
            for (int j = l; j <= r; ++j)
                add(a[j], ans[i]);
            for (int j = l; j <= r; ++j)
                --cnt[a[j]];
        }
        else
            ask[++m] = {l, r, i, (l - 1) / b};
    }
    sort(ask + 1, ask + m + 1);
    for (int i = 1; i <= m;)
    {
        int block = ask[i].block, e = (block + 1) * b, r = e;
        Result best = {0, 0};
        while (i <= m && ask[i].block == block)
        {
            auto t = ask[i++];
            while (r < t.r)
                add(a[++r], best);
            ans[t.id] = best;
            for (int j = e; j >= t.l; --j)
                add(a[j], ans[t.id]);
            for (int j = t.l; j <= e; ++j)
                --cnt[a[j]];
        }
        for (int j = e + 1; j <= r; ++j)
            --cnt[a[j]];
    }
    for (int i = 1; i <= q; ++i)
        printf("%d %lld\n", -ans[i].second, ans[i].first);
}
