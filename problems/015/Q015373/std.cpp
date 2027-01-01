#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int l[N][N], r[N][N], up[N][N], down[N][N], d[N][N];
char a[N][N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (a[i] + 1);
        int last[26] = {};
        for (int j = 1; j <= m; ++j)
        {
            int &x = last[a[i][j] - 'a'];
            l[i][j] = x;
            if (x)
                r[i][x] = j;
            x = j;
        }
    }
    for (int j = 1; j <= m; ++j)
    {
        for (int i = 1; i <= n;)
        {
            int h = i;
            while (h < n && a[h + 1][j] == a[i][j])
                ++h;
            for (int x = i; x <= h; ++x)
            {
                up[x][j] = i - 1;
                if (h < n)
                    down[x][j] = h + 1;
            }
            i = h + 1;
        }
    }
    memset(d, -1, sizeof(d));
    queue<pair<int, int>> q;
    d[1][1] = 0;
    q.push({1, 1});
    int cnt = 0;
    long long sum = 0;
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        ++cnt;
        sum += d[x][y];
        if (d[x][y] == k)
            continue;
        int u[] = {x, x, up[x][y], down[x][y]};
        int v[] = {l[x][y], r[x][y], y, y};
        for (int i = 0; i < 4; ++i)
        {
            int nx = u[i], ny = v[i];
            if (!nx || !ny || d[nx][ny] >= 0)
                continue;
            d[nx][ny] = d[x][y] + 1;
            q.push({nx, ny});
        }
    }
    cout << cnt << " " << sum;
}
