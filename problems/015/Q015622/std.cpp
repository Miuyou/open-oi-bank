#include <bits/stdc++.h>
using namespace std;
const int N = 510, inf = 1000000000;
using State = tuple<int, int, int, int>;
int n, m, d[N][N][2];
char a[N][N];
priority_queue<State, vector<State>, greater<State>> q;
bool ok(int x, int y)
{
    return x >= 1 && x <= n && y >= 1 && y <= m && a[x][y] == '.';
}
void relax(int x, int y, int b, int t)
{
    if (d[x][y][b] <= t)
        return;
    d[x][y][b] = t;
    q.push({t, x, y, b});
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (a[i] + 1);
        for (int j = 1; j <= m; ++j)
            d[i][j][0] = d[i][j][1] = inf;
    }
    relax(1, 1, 0, 0);
    while (!q.empty())
    {
        auto [t, x, y, b] = q.top();
        q.pop();
        if (t != d[x][y][b])
            continue;
        if (b == 0)
        {
            if (ok(x, y - 1))
                relax(x, y - 1, 0, t + 1);
            if (ok(x, y + 2))
                relax(x, y + 1, 0, t + 1);
            for (int i : {x - 1, x + 1})
            {
                if (ok(i, y) && ok(i, y + 1))
                {
                    relax(min(i, x), y, 1, t + 3);
                    relax(min(i, x), y + 1, 1, t + 3);
                }
            }
        }
        else
        {
            if (ok(x - 1, y))
                relax(x - 1, y, 1, t + 1);
            if (ok(x + 2, y))
                relax(x + 1, y, 1, t + 1);
            for (int j : {y - 1, y + 1})
            {
                if (ok(x, j) && ok(x + 1, j))
                {
                    relax(x, min(y, j), 0, t + 3);
                    relax(x + 1, min(y, j), 0, t + 3);
                }
            }
        }
    }
    int ans = d[n - 1][m][1];
    cout << (ans == inf ? -1 : ans);
}
