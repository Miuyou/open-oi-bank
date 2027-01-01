#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const long long INF = 1LL << 60;
struct Edge
{
    int y;
    long long w;
};
vector<Edge> e;
vector<int> v[N];
int d[N], cur[N];
int add(int x, int y, long long w)
{
    int i = e.size();
    v[x].push_back(i);
    e.push_back({y, w});
    v[y].push_back(i + 1);
    e.push_back({x, 0});
    return i;
}
bool bfs(int n, int s, int t)
{
    fill(d, d + n + 1, -1);
    queue<int> q;
    q.push(s);
    d[s] = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i : v[x])
        {
            int y = e[i].y;
            if (!e[i].w || d[y] != -1)
                continue;
            d[y] = d[x] + 1;
            q.push(y);
        }
    }
    return d[t] != -1;
}
long long dfs(int x, int t, long long lim)
{
    if (x == t)
        return lim;
    long long ans = 0;
    for (int &j = cur[x]; j < (int)v[x].size(); ++j)
    {
        int i = v[x][j], y = e[i].y;
        if (!e[i].w || d[y] != d[x] + 1)
            continue;
        long long z = dfs(y, t, min(lim - ans, e[i].w));
        e[i].w -= z;
        e[i ^ 1].w += z;
        ans += z;
        if (ans == lim)
            break;
    }
    return ans;
}
long long flow(int n, int s, int t)
{
    long long ans = 0;
    while (bfs(n, s, t))
    {
        fill(cur, cur + n + 1, 0);
        ans += dfs(s, t, INF);
    }
    return ans;
}
int l[N], r[N], p[N];
vector<int> a;
int main()
{
    int n, c;
    cin >> n >> c;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i] >> p[i];
        sum += p[i];
        a.push_back(l[i]);
        a.push_back(r[i]);
    }
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    int k = a.size(), s = n + k, t = s + 1;
    for (int i = 1; i <= n; ++i)
        add(s, i, p[i]);
    for (int j = 1; j < k; ++j)
    {
        int len = a[j] - a[j - 1];
        add(n + j, t, 1LL * c * len);
        for (int i = 1; i <= n; ++i)
        {
            if (l[i] <= a[j - 1] && a[j] <= r[i])
                add(i, n + j, len);
        }
    }
    cout << (flow(t, s, t) == sum ? "YES" : "NO");
}
