#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
const int N = 510;
int n, m;
string a[N];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
map<vector<pii>, int> cnt;
vector<pii> shape(int i, int j)
{
    queue<pii> q;
    vector<pii> v, best;
    q.push({i, j});
    a[i][j] = '.';
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        v.push_back({x, y});
        for (int k = 0; k < 4; ++k)
        {
            int u = x + dx[k], w = y + dy[k];
            if (u < 0 || u >= n || w < 0 || w >= m || a[u][w] != '#')
                continue;
            q.push({u, w});
            a[u][w] = '.';
        }
    }
    for (int k = 0; k < 4; ++k)
    {
        sort(v.begin(), v.end());
        auto [x, y] = v[0];
        vector<pii> cur;
        for (auto &[u, w] : v)
        {
            cur.push_back({u - x, w - y});
            swap(u, w);
            u = -u;
        }
        if (!k || cur < best)
            best = cur;
    }
    return best;
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    int ans = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (a[i][j] == '#')
                ans = max(ans, ++cnt[shape(i, j)]);
    cout << cnt.size() << " " << ans;
}
