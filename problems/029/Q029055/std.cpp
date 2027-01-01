#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 12 + 1;
const ll inf = 1LL << 60;
int n, m, K, s[N][N];
ll a, b, f[N][N][N][N][N], ans1, ans2;

void work(int x, int y, int u, int v)
{
    int red = s[u][v] - s[x - 1][v] - s[u][y - 1] + s[x - 1][y - 1];
    int area = (u - x + 1) * (v - y + 1);
    f[x][y][u][v][1] = min(a + area - red, b + red);
    for (int k = 2; k <= K; ++k)
    {
        ll h = inf, w = inf;
        for (int i = x; i < u; ++i)
            for (int j = 1; j < k; ++j)
                h = min(h, f[x][y][i][v][j] + f[i + 1][y][u][v][k - j]);
        for (int i = y; i < v; ++i)
            for (int j = 1; j < k; ++j)
                w = min(w, f[x][y][u][i][j] + f[x][i + 1][u][v][k - j]);
        f[x][y][u][v][k] = min(h, w);
        if (x == 1 && y == 1 && u == n && v == m && k == K)
        {
            ans1 = h;
            ans2 = w;
        }
    }
}

int main()
{
    cin >> n >> m >> K >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            char c;
            cin >> c;
            s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + (c == 'R');
        }
    }
    for (int h = 1; h <= n; ++h)
        for (int w = 1; w <= m; ++w)
            for (int x = 1; x + h - 1 <= n; ++x)
                for (int y = 1; y + w - 1 <= m; ++y)
                    work(x, y, x + h - 1, y + w - 1);
    cout << (ans1 == inf ? -1 : ans1) << " " << (ans2 == inf ? -1 : ans2) << "\n";
    return 0;
}
