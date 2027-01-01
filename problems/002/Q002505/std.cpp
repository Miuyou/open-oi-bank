#include <bits/stdc++.h>
using namespace std;
struct Node
{
    int end;
    long long save;
} a[200010];
using Item = pair<long long, int>;
priority_queue<Item, vector<Item>, greater<Item>> q;
int main()
{
    int n, k, p, m = 0;
    scanf("%d%d%d", &n, &k, &p);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t, d, c, b;
        int w;
        scanf("%lld%lld%lld%lld%d", &t, &d, &c, &b, &w);
        ans += t * d + 1LL * i * p;
        q.push({1LL * i * p, 1});
        long long v = t * (d - c) - b;
        if (v > 0)
            a[++m] = {k + n - w, v};
    }
    sort(a + 1, a + m + 1, [](Node x, Node y)
         { return x.end < y.end; });
    for (int i = 1; i <= m; ++i)
    {
        q.push({a[i].save, 0});
        if ((int)q.size() > a[i].end)
            q.pop();
    }
    int rent = n;
    while (!q.empty())
    {
        ans -= q.top().first;
        rent -= q.top().second;
        q.pop();
    }
    printf("%lld %d\n", ans, rent);
}
