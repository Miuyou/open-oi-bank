#include <bits/stdc++.h>
using namespace std;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
vector<string> g;
int h, w;
int flood(int i, int j)
{
    queue<pair<int, int>> q;
    q.push({i, j});
    g[i][j] = '#';
    int ans = 0;
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        if (x % 2 && y % 2)
            ans++;
        for (int k = 0; k < 4; ++k)
        {
            int u = x + dx[k], v = y + dy[k];
            if (u < 0 || u >= h || v < 0 || v >= w || g[u][v] == '#')
                continue;
            g[u][v] = '#';
            q.push({u, v});
        }
    }
    return ans;
}
int main()
{
    int n, x = 0, y = 0, l = 0, r = 0, a = 0, b = 0;
    string s, dir = "DLRU";
    cin >> n >> s;
    for (char c : s)
    {
        int k = dir.find(c);
        x += dx[k];
        y += dy[k];
        l = min(l, x);
        r = max(r, x);
        a = min(a, y);
        b = max(b, y);
    }
    h = (r - l) * 2 + 5;
    w = (b - a) * 2 + 5;
    g.assign(h, string(w, '.'));
    x = 2 - 2 * l;
    y = 2 - 2 * a;
    g[x][y] = '#';
    for (char c : s)
    {
        int k = dir.find(c);
        for (int i = 0; i < 2; ++i)
        {
            x += dx[k];
            y += dy[k];
            g[x][y] = '#';
        }
    }
    flood(0, 0);
    int cnt = 0, sum = 0;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (g[i][j] == '.')
            {
                int t = flood(i, j);
                if (t)
                    cnt++, sum += t;
            }
    cout << cnt << " " << sum;
}
