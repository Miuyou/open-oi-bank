#include <bits/stdc++.h>
using namespace std;
const int N = 410;
const int M = 4010;
struct edge
{
    int x, y, w;
    bool operator<(const edge &b) const
    {
        return w < b.w;
    }
} e[M];
int mat[N], vis[N], tim, n, m;
vector<int> v[N];
bool active[M], used[N];
bool dfs(int x)
{
    for (int i : v[x])
    {
        if (!active[i])
            continue;
        int y = e[i].y;
        if (vis[y] == tim)
            continue;
        vis[y] = tim;
        if (!mat[y] || dfs(e[mat[y]].x))
        {
            mat[y] = i;
            return true;
        }
    }
    return false;
}
bool extend()
{
    fill(used + 1, used + n + 1, false);
    for (int i = 1; i <= m; ++i)
    {
        if (mat[i])
            used[e[mat[i]].x] = true;
    }
    tim++;
    for (int i = 1; i <= n; ++i)
    {
        if (!used[i] && dfs(i))
            return true;
    }
    return false;
}
int main()
{
    int k, t;
    cin >> n >> m >> k >> t;
    for (int i = 1; i <= k; ++i)
        cin >> e[i].x >> e[i].y >> e[i].w;
    sort(e + 1, e + k + 1);
    int l = 1, cur = 0, best = 0, low = 0;
    bool found = false;
    for (int r = 1; r <= k; ++r)
    {
        active[r] = true;
        v[e[r].x].push_back(r);
        cur += extend();
        while (cur >= t)
        {
            int w = e[r].w - e[l].w;
            if (!found || w < best || (w == best && e[l].w > low))
            {
                found = true;
                best = w;
                low = e[l].w;
            }
            active[l] = false;
            int y = e[l].y;
            if (mat[y] == l)
            {
                mat[y] = 0;
                cur--;
                cur += extend();
            }
            l++;
        }
    }
    if (found)
        cout << best << " " << low;
    else
        cout << "NO";
}
