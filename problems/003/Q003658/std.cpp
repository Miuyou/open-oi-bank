#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int n, deg[N];
void read_graph()
{
    for (int i = 1; i <= n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
        deg[x]++;
        deg[y]++;
    }
}
long long h[N];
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
            h[y] = max(h[y], h[x] + e.w);
            if (--deg[y] == 1)
                q.push(y);
        }
    }
}
int idx[N * 2], k;
long long pos[N * 2], len;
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
            len += e.w;
            pre = x;
            x = e.y;
            break;
        }
    } while (x != s);
}
long long ans[N];
void calc()
{
    for (int i = 1; i <= k; ++i)
    {
        idx[i + k] = idx[i];
        pos[i + k] = pos[i] + len;
    }
    deque<int> q;
    int j = 1;
    for (int i = 1; i <= k; ++i)
    {
        while (!q.empty() && q.front() < i)
            q.pop_front();
        while (j < i + k && 2 * (pos[j] - pos[i]) <= len)
        {
            while (!q.empty())
            {
                int y = q.back();
                if (h[idx[y]] + pos[y] > h[idx[j]] + pos[j])
                    break;
                q.pop_back();
            }
            q.push_back(j++);
        }
        int y = q.front();
        ans[idx[i]] = max(ans[idx[i]], h[idx[y]] + pos[y] - pos[i]);
    }
}
int main()
{
    cin >> n;
    read_graph();
    peel();
    walk();
    calc();
    reverse(idx + 1, idx + k + 1);
    reverse(pos + 1, pos + k + 1);
    for (int i = 1; i <= k; ++i)
        pos[i] = len - pos[i];
    calc();
    int id = idx[1];
    for (int i = 2; i <= k; ++i)
    {
        int x = idx[i];
        if (ans[x] < ans[id] || (ans[x] == ans[id] && x < id))
            id = x;
    }
    cout << id << " " << ans[id];
}
