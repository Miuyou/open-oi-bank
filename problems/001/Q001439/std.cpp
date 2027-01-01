#include <bits/stdc++.h>
using namespace std;
string a[1010];
bool vis[1010][1010];
queue<pair<int, int>> body;
int main()
{
    int n, m, q, x = 0, y = 0;
    cin >> n >> m >> q;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] == 'S')
                x = i, y = j;
        }
    }
    string s;
    cin >> s;
    body.push({x, y});
    vis[x][y] = true;
    for (int i = 0; i < q; ++i)
    {
        if (s[i] == 'U')
            --x;
        if (s[i] == 'D')
            ++x;
        if (s[i] == 'L')
            --y;
        if (s[i] == 'R')
            ++y;
        if (x < 0 || x >= n || y < 0 || y >= m || a[x][y] == '#')
        {
            cout << i + 1;
            return 0;
        }
        if (a[x][y] != '*')
        {
            auto [u, v] = body.front();
            body.pop();
            vis[u][v] = false;
        }
        if (vis[x][y])
        {
            cout << i + 1;
            return 0;
        }
        a[x][y] = '.';
        vis[x][y] = true;
        body.push({x, y});
    }
    cout << 0 << " " << body.size() << " " << x + 1 << " " << y + 1;
}
