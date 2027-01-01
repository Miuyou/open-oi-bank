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
int a[N], cnt[N], freeCnt[N], w[N];
long long ans[N], cur;
long long cost(int x)
{
    if (cnt[x] < freeCnt[x])
        return 0;
    return 1LL * w[x] * (2 * (cnt[x] - freeCnt[x]) + 1);
}
void add(int x)
{
    cur += cost(x);
    ++cnt[x];
}
void del(int x)
{
    --cnt[x];
    cur -= cost(x);
}
int main()
{
    int n, q;
    cin >> n >> q;
    int b = max(1, (int)sqrt(n));
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &freeCnt[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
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
        ans[t.id] = cur;
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", ans[i]);
}
