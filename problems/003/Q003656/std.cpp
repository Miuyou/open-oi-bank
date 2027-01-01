#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w, id;
};
vector<edge> v[N];
int n, deg[N];
void read_graph()
{
    for (int i = 1; i <= n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w, i});
        v[y].push_back({x, w, i});
        deg[x]++;
        deg[y]++;
    }
}
long long h[N], diam;
void peel()
{
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        if (deg[i] == 1)
            q.push(i);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        deg[x] = 0;
        for (auto e : v[x])
        {
            int y = e.y;
            if (!deg[y])
                continue;
            diam = max(diam, h[y] + h[x] + e.w);
            h[y] = max(h[y], h[x] + e.w);
            if (--deg[y] == 1)
                q.push(y);
        }
    }
}
int idx[N], road[N], k;
long long pos[N], len;
void walk()
{
    int s = 1;
    while (!deg[s])
        s++;
    int x = s, pre = 0;
    do
    {
        idx[++k] = x;
        pos[k] = len;
        for (auto e : v[x])
        {
            if (!deg[e.y] || e.y == pre)
                continue;
            road[k] = e.id;
            len += e.w;
            pre = x;
            x = e.y;
            break;
        }
    } while (x != s);
}
long long left_max[N], right_max[N], pre[N], suf[N];
int main()
{
    cin >> n;
    read_graph();
    peel();
    walk();
    long long best = h[idx[1]] - pos[1];
    left_max[1] = h[idx[1]] + pos[1];
    for (int i = 2; i <= k; ++i)
    {
        long long w = h[idx[i]];
        pre[i] = max(pre[i - 1], best + w + pos[i]);
        best = max(best, w - pos[i]);
        left_max[i] = max(left_max[i - 1], w + pos[i]);
    }
    best = h[idx[k]] + pos[k];
    right_max[k] = h[idx[k]] - pos[k];
    for (int i = k - 1; i >= 1; --i)
    {
        long long w = h[idx[i]];
        suf[i] = max(suf[i + 1], best + w - pos[i]);
        best = max(best, w + pos[i]);
        right_max[i] = max(right_max[i + 1], w - pos[i]);
    }
    long long ans = 1LL << 60;
    int id = 0;
    for (int i = 1; i <= k; ++i)
    {
        long long cur = max(diam, max(pre[i], suf[i + 1]));
        if (i < k)
            cur = max(cur, len + left_max[i] + right_max[i + 1]);
        if (cur < ans || (cur == ans && road[i] < id))
        {
            ans = cur;
            id = road[i];
        }
    }
    cout << id << " " << ans;
}
