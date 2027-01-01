#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m;
char a[N][N];

struct node
{
    int x, y;
};
bool vis[N][N];
int best;
int work(int t)
{
    memset(vis, 0, sizeof(vis));
    queue<node> q;
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (!vis[i][j] && a[i][j] == '#')
            {
                ++ans;
                int cnt = 0;
                q.push({i, j});
                vis[i][j] = 1;
                while (!q.empty())
                {
                    auto [x, y] = q.front();
                    q.pop();
                    ++cnt;
                    for (int u = x - 1; u <= x + 1; ++u)
                        for (int v = y - 1; v <= y + 1; ++v)
                        {
                            if (t == 4 && x != u && y != v)
                                continue;
                            if (!vis[u][v] && a[u][v] == '#')
                            {
                                q.push({u, v});
                                vis[u][v] = 1;
                            }
                        }
                }
                if (t == 8)
                    best = max(best, cnt);
            }
    return ans;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    int p = work(4), r = work(8);
    cout << p << " " << r << " " << best;
}
