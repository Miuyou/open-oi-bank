#include <bits/stdc++.h>
using namespace std;
int n, m, k, t, ans;
string s;
bool use[30], vis[30];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
int flood(int p)
{
    vis[p] = true;
    int cnt = 1;
    for (int i = 0; i < 4; ++i)
    {
        int x = p / m + dx[i], y = p % m + dy[i];
        if (x < 0 || x >= n || y < 0 || y >= m)
            continue;
        int v = x * m + y;
        if (use[v] && !vis[v])
            cnt += flood(v);
    }
    return cnt;
}
void dfs(int p, int left, int stars)
{
    if (stars > t || stars + left < t)
        return;
    if (!left)
    {
        fill(vis, vis + n * m, false);
        if (flood(p - 1) == k)
            ans++;
        return;
    }
    for (int i = p; i + left <= n * m; ++i)
    {
        use[i] = true;
        dfs(i + 1, left - 1, stars + (s[i] == '*'));
        use[i] = false;
    }
}
int main()
{
    cin >> n >> m >> k >> t;
    for (int i = 0; i < n; ++i)
    {
        string a;
        cin >> a;
        s += a;
    }
    dfs(0, k, 0);
    cout << ans;
}
