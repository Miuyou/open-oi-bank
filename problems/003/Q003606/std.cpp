#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct Query
{
    int l, r, id, block, k;
    bool operator<(const Query &other) const
    {
        if (block != other.block)
            return block < other.block;
        if (block & 1)
            return r > other.r;
        return r < other.r;
    }
} ask[N];
int a[N], cnt[N], num[N], bel[N], ans[N];
void add(int x)
{
    if (!cnt[x])
        ++num[bel[x]];
    ++cnt[x];
}
void del(int x)
{
    --cnt[x];
    if (!cnt[x])
        --num[bel[x]];
}
int kth(int n, int b, int k)
{
    for (int i = 1; i <= n; i += b)
    {
        if (k > num[bel[i]])
        {
            k -= num[bel[i]];
            continue;
        }
        for (int j = i; j < i + b && j <= n; ++j)
        {
            if (cnt[j] && --k == 0)
                return j;
        }
    }
    return 0;
}
int main()
{
    int n, q;
    cin >> n >> q;
    int b = max(1, (int)sqrt(n));
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        bel[i] = (i - 1) / b;
    }
    for (int i = 1; i <= q; ++i)
    {
        auto &t = ask[i];
        scanf("%d%d%d", &t.l, &t.r, &t.k);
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
        ans[t.id] = kth(n, b, t.k);
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
