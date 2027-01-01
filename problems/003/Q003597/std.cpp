#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct Query
{
    int l, r, id, block, x, y;
    bool operator<(const Query &other) const
    {
        if (block != other.block)
            return block < other.block;
        if (block & 1)
            return r > other.r;
        return r < other.r;
    }
} ask[N];
int a[N], cnt[N], s[N], ans[N];
void add(int x)
{
    ++cnt[x];
    ++s[cnt[x]];
}
void del(int x)
{
    --s[cnt[x]];
    --cnt[x];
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
        scanf("%d%d%d%d", &t.l, &t.r, &t.x, &t.y);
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
        ans[t.id] = s[t.x] - s[t.y + 1];
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
