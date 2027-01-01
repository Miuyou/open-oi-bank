#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 62;
struct edge
{
    int y, w;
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
int n, m;

long long a[N], b[N];
vector<edge> v[N], u[N];
void work(vector<edge> g[], int s, long long d[])
{
    priority_queue<node> q;
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        auto [x, t] = q.top();
        q.pop();
        if (d[x] != t)
            continue;
        for (auto [y, w] : g[x])
            if (t + w < d[y])
            {
                d[y] = t + w;
                q.push({y, d[y]});
            }
    }
}

const int M = 200010;
int x[M], y[M], w[M], p[N], rk[N], s[N];
bool good[M];
bool cmp(int i, int j)
{
    return a[i] < a[j];
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> y[i] >> w[i];
        v[x[i]].push_back({y[i], w[i]});
        u[y[i]].push_back({x[i], w[i]});
    }
    work(v, 1, a);
    work(u, n, b);
    for (int i = 1; i <= n; ++i)
        p[i] = i;
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
        rk[p[i]] = i;
    for (int i = 1; i <= m; ++i)
    {
        if (a[x[i]] == inf || b[y[i]] == inf)
            continue;
        if (a[x[i]] + w[i] + b[y[i]] != a[n])
            continue;
        good[i] = 1;
        s[rk[x[i]]]++;
        s[rk[y[i]]]--;
    }
    for (int i = 1; i <= n; ++i)
        s[i] += s[i - 1];
    for (int i = 1; i <= m; ++i)
        printf("%d ", good[i] && s[rk[x[i]]] == 1);
}
