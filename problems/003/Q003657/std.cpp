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
const int mod = 1000000007;
struct state
{
    long long val, cnt;
} block[N], all[N];
state merge_state(state a, state b)
{
    if (a.val > b.val)
        return a;
    if (a.val < b.val)
        return b;
    return {a.val, (a.cnt + b.cnt) % mod};
}
state join(state a, state b, int c)
{
    return {a.val + b.val + c, a.cnt * b.cnt % mod};
}
void peel()
{
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        block[i] = all[i] = {0, 1};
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
            state a = join(all[y], all[x], 0);
            state b = join(block[y], block[x], e.w);
            all[y] = merge_state(a, b);
            block[y] = join(block[y], all[x], 0);
            if (--deg[y] == 1)
                q.push(y);
        }
    }
}
int idx[N], w[N], k;
void walk()
{
    int s = 1;
    while (!deg[s])
        s++;
    int x = s, pre = 0;
    do
    {
        idx[++k] = x;
        for (auto e : v[x])
        {
            if (!deg[e.y] || e.y == pre)
                continue;
            w[k] = e.w;
            pre = x;
            x = e.y;
            break;
        }
    } while (x != s);
}
state solve(int first)
{
    state f[2] = {{-1, 0}, {-1, 0}};
    f[first] = {0, 1};
    for (int i = 1; i <= k; ++i)
    {
        int x = idx[i];
        state g[2] = {{-1, 0}, {-1, 0}};
        for (int a = 0; a <= 1; ++a)
        {
            if (f[a].val < 0)
                continue;
            for (int b = 0; a + b <= 1; ++b)
            {
                state cur = a + b ? block[x] : all[x];
                g[b] = merge_state(g[b], join(f[a], cur, b * w[i]));
            }
        }
        f[0] = g[0];
        f[1] = g[1];
    }
    return f[first];
}
int main()
{
    cin >> n;
    read_graph();
    peel();
    walk();
    state ans = merge_state(solve(0), solve(1));
    cout << ans.val << " " << ans.cnt;
}
