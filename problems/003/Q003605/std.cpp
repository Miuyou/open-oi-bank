#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct Query
{
    int x, y, id, sign, block;
    bool operator<(const Query &other) const
    {
        if (block != other.block)
            return block < other.block;
        return block & 1 ? y > other.y : y < other.y;
    }
} ask[N * 4];
int p[N], lcnt[N], rcnt[N], tot, B;
long long ans[N];
void put(int x, int y, int id, int sign)
{
    ask[++tot] = {x, y, id, sign, x / B};
}
int main()
{
    int n, q;
    cin >> n >> q;
    B = sqrt(n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = 1; i <= q; ++i)
    {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        put(b, d, i, 1);
        put(a - 1, d, i, -1);
        put(b, c - 1, i, -1);
        put(a - 1, c - 1, i, 1);
        ans[i] = -max(0, min(b, d) - max(a, c) + 1);
    }
    sort(ask + 1, ask + tot + 1);
    int x = 0, y = 0;
    long long cur = 0;
    for (int i = 1; i <= tot; ++i)
    {
        auto t = ask[i];
        while (x < t.x)
        {
            int v = p[++x];
            cur += rcnt[v];
            ++lcnt[v];
        }
        while (x > t.x)
        {
            int v = p[x--];
            cur -= rcnt[v];
            --lcnt[v];
        }
        while (y < t.y)
        {
            int v = p[++y];
            cur += lcnt[v];
            ++rcnt[v];
        }
        while (y > t.y)
        {
            int v = p[y--];
            cur -= lcnt[v];
            --rcnt[v];
        }
        ans[t.id] += t.sign * cur;
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", ans[i]);
}
