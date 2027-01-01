#include <bits/stdc++.h>
using namespace std;
const int N = 510;
int n, m, dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];

int c[N][N], cnt;
void dfs(int x, int y)
{
    c[x][y] = cnt;
    for (int i = 0; i < 4; ++i)
    {
        int u = x + dx[i], v = y + dy[i];
        if (a[u][v] == '#' && !c[u][v])
            dfs(u, v);
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '#' && !c[i][j])
            {
                ++cnt;
                dfs(i, j);
            }
    int ans = INT_MAX, ways = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '.')
            {
                set<int> s;
                for (int k = 0; k < 4; ++k)
                    s.insert(c[i + dx[k]][j + dy[k]]);
                s.erase(0);
                int t = cnt + 1 - (int)s.size();
                if (t < ans)
                {
                    ans = t;
                    ways = 0;
                }
                if (t == ans)
                    ++ways;
            }
    cout << ans << " " << ways;
}
