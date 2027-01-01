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
int a[N], cnt[N], seg, singleCnt;
pair<int, int> ans[N];
void calc(int x, int d)
{
    if (x > 0 && cnt[x] && !cnt[x - 1])
    {
        seg += d;
        if (!cnt[x + 1])
            singleCnt += d;
    }
}
void change(int x, int d)
{
    for (int i = x - 1; i <= x + 1; ++i)
        calc(i, -1);
    cnt[x] += d;
    for (int i = x - 1; i <= x + 1; ++i)
        calc(i, 1);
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
            change(a[--l], 1);
        while (r < t.r)
            change(a[++r], 1);
        while (l < t.l)
            change(a[l++], -1);
        while (r > t.r)
            change(a[r--], -1);
        ans[t.id] = {seg, singleCnt};
    }
    for (int i = 1; i <= q; ++i)
        printf("%d %d\n", ans[i].first, ans[i].second);
}
