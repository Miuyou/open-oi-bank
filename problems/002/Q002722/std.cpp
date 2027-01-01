#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int n, sz[N], ans = N;
void dfs(int x, int fa)
{
    sz[x] = 1;
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        sz[x] += sz[y];
    }
}
void work(int x, int fa, int s)
{
    if (sz[x] <= n / 2 && s - sz[x] <= n / 2)
        ans = min(ans, sz[x]);
    for (auto y : v[x])
        if (y != fa)
            work(y, x, s);
}
int main()
{
    int s;
    cin >> n >> s;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(s, 0);
    for (auto y : v[s])
    {
        if (sz[y] <= n / 2)
            continue;
        work(y, s, sz[y]);
        cout << (ans == N ? -1 : ans);
        return 0;
    }
    cout << 0;
}
