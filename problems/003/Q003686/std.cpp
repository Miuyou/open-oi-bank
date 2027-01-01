#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y;
    long long w;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &b) const
    {
        return d > b.d;
    }
};
vector<edge> v[N];
long long a[N], d[N], pre[N];
priority_queue<node> heap;
int main()
{
    int n, m, q, s;
    cin >> n >> m >> q >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[y].push_back({x, w - a[y] + a[x]});
    }
    fill(d + 1, d + n + 1, 1LL << 60);
    d[s] = 0;
    heap.push({s, 0});
    while (!heap.empty())
    {
        node u = heap.top();
        heap.pop();
        if (u.d != d[u.x])
            continue;
        for (auto e : v[u.x])
        {
            if (d[e.y] <= u.d + e.w)
                continue;
            d[e.y] = u.d + e.w;
            heap.push({e.y, d[e.y]});
        }
    }
    vector<long long> b;
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] <= 1000000000000LL)
            b.push_back(d[i]);
    }
    sort(b.begin(), b.end());
    for (int i = 0; i < (int)b.size(); ++i)
        pre[i + 1] = pre[i] + b[i];
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        int t = lower_bound(b.begin(), b.end(), k) - b.begin();
        printf("%lld\n", k * t - pre[t]);
    }
}
