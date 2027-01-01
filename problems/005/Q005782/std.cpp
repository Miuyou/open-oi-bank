#include <bits/stdc++.h>
using namespace std;
const int N = 3010, inf = 1000000000;
struct edge
{
    int y, w;
};
vector<edge> e;
vector<int> v[N];
int s, t, d[N], cur[N];
void add(int x, int y, int w)
{
    v[x].push_back(e.size());
    e.push_back({y, w});
    v[y].push_back(e.size());
    e.push_back({x, 0});
}
bool bfs()
{
    memset(d, 0, sizeof d);
    memset(cur, 0, sizeof cur);
    queue<int> q;
    q.push(s);
    d[s] = 1;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i : v[x])
        {
            int y = e[i].y;
            if (e[i].w && !d[y])
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
        }
    }
    return d[t] != 0;
}
int dfs(int x, int f)
{
    if (x == t)
        return f;
    int sum = 0;
    for (int &j = cur[x]; j < (int)v[x].size(); ++j)
    {
        int i = v[x][j], y = e[i].y;
        if (!e[i].w || d[y] != d[x] + 1)
            continue;
        int k = dfs(y, min(f - sum, e[i].w));
        e[i].w -= k;
        e[i ^ 1].w += k;
        sum += k;
        if (sum == f)
            break;
    }
    return sum;
}
int flow()
{
    int ans = 0;
    while (bfs())
        ans += dfs(s, inf);
    return ans;
}

int b[N];
void limit(int x, int y, int l, int r)
{
    add(x, y, r - l);
    b[x] -= l;
    b[y] += l;
}
bool check(int n)
{
    s = n + 1;
    t = s + 1;
    int a = 0, c = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (b[i] > 0)
        {
            add(s, i, b[i]);
            a += b[i];
        }
        else if (b[i] < 0)
        {
            add(i, t, -b[i]);
            c -= b[i];
        }
    }
    return a == c && flow() == a;
}

int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y, l, r;
        cin >> x >> y >> l >> r;
        limit(x, y, l, r);
    }
    int id = e.size();
    add(n, 1, inf);
    if (!check(n))
    {
        cout << -1;
        return 0;
    }
    int base = e[id ^ 1].w;
    for (int i = id; i < (int)e.size(); ++i)
        e[i].w = 0;
    vector<edge> bak = e;
    s = 1;
    t = n;
    int hi = base + flow();
    e.swap(bak);
    swap(s, t);
    int lo = base - flow();
    cout << lo << ' ' << hi;
}
