#include <bits/stdc++.h>
using namespace std;
const int N = 1010, mod = 1000000007;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
string a[N];
int n, m, d[N][N], cnt[N][N];
vector<pair<int, int>> p[26];
queue<pair<int, int>> q;
void add(int x, int y, int z, int c)
{
    if (x < 0 || x >= n || y < 0 || y >= m || a[x][y] == '#')
        return;
    if (d[x][y] == -1)
    {
        d[x][y] = z;
        q.push({x, y});
    }
    if (d[x][y] == z)
        cnt[x][y] = (cnt[x][y] + c) % mod;
}
int main()
{
    cin >> n >> m;
    memset(d, -1, sizeof(d));
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
        {
            char c = a[i][j];
            if (c == 'S')
                add(i, j, 0, 1);
            if (c >= 'a' && c <= 'z')
                p[c - 'a'].push_back({i, j});
        }
    }
    for (int z = 1; !q.empty(); ++z)
    {
        int sum[26] = {};
        bool seen[26] = {};
        for (int t = q.size(); t; --t)
        {
            auto [x, y] = q.front();
            q.pop();
            if (a[x][y] == 'T')
            {
                cout << d[x][y] << " " << cnt[x][y];
                return 0;
            }
            for (int i = 0; i < 4; ++i)
                add(x + dx[i], y + dy[i], z, cnt[x][y]);
            int k = a[x][y] - 'a';
            if (k < 0 || k >= 26)
                continue;
            seen[k] = true;
            sum[k] = (sum[k] + cnt[x][y]) % mod;
        }
        for (int k = 0; k < 26; ++k)
            if (seen[k])
            {
                for (auto [x, y] : p[k])
                    add(x, y, z, sum[k]);
                p[k].clear();
            }
    }
    cout << -1;
}
