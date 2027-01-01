#include <bits/stdc++.h>
using namespace std;
const int N = 510;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
string a[N];
queue<pair<int, int>> q;
set<vector<pair<int, int>>> S;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] != '#')
                continue;
            vector<pair<int, int>> b;
            q.push({i, j});
            a[i][j] = '.';
            while (!q.empty())
            {
                auto [x, y] = q.front();
                q.pop();
                b.push_back({x - i, y - j});
                for (int k = 0; k < 4; ++k)
                {
                    int u = x + dx[k], v = y + dy[k];
                    if (u < 0 || u >= n || v < 0 || v >= m || a[u][v] != '#')
                        continue;
                    a[u][v] = '.';
                    q.push({u, v});
                }
            }
            S.insert(b);
        }
    cout << S.size();
}
