#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
long long a[N];
int l[N], r[N], vis[N], x[N], y[N], n;
char s[N];
struct node
{
    int u, v;
    long long d;
    bool operator<(const node &b) const
    {
        if (d != b.d)
            return d > b.d;
        return u > b.u;
    }
};
priority_queue<node> q;
void add(int u, int v)
{
    if (u && v <= n && s[u] != s[v])
        q.push({u, v, abs(a[u] - a[v])});
}
int main()
{
    cin >> n >> (s + 1);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        l[i] = i - 1;
        r[i] = i + 1;
        add(i - 1, i);
    }
    int k = 0;
    while (!q.empty())
    {
        auto t = q.top();
        q.pop();
        int u = t.u, v = t.v;
        if (vis[u] || vis[v] || abs(a[u] - a[v]) != t.d)
            continue;
        x[++k] = u;
        y[k] = v;
        vis[u] = vis[v] = 1;
        int p = l[u], b = r[v];
        r[p] = b;
        l[b] = p;
        if (p)
        {
            a[p] += a[u];
            add(l[p], p);
        }
        if (b <= n)
        {
            a[b] += a[v];
            add(b, r[b]);
        }
        add(p, b);
    }
    printf("%d\n", k);
    for (int i = 1; i <= k; ++i)
        printf("%d %d\n", x[i], y[i]);
}
