#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
int a[N][N];
queue<pair<int, int>> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= m; ++j)
            a[i][j] = s[j - 1] == '#';
    }
    a[0][0] = 2;
    q.push({0, 0});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int k = 0; k < 4; ++k)
        {
            int u = x + dx[k], v = y + dy[k];
            if (u < 0 || u > n + 1 || v < 0 || v > m + 1 || a[u][v])
                continue;
            a[u][v] = 2;
            q.push({u, v});
        }
    }
    int sea = 0, lake = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == 1)
                for (int k = 0; k < 4; ++k)
                {
                    int t = a[i + dx[k]][j + dy[k]];
                    if (t == 2)
                        sea++;
                    if (!t)
                        lake++;
                }
    cout << sea << " " << lake;
}
