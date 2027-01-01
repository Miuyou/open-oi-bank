#include <bits/stdc++.h>
using namespace std;
const int N = 405;
int n, m, h, w, s, d[N][N];
char a[N][N], b[15][15];
int main()
{
    cin >> n >> m >> h >> w;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= h; ++i)
        cin >> (b[i] + 1);
    for (int i = 1; i + h - 1 <= n; ++i)
    {
        for (int j = 1; j + w - 1 <= m; ++j)
        {
            int cnt = 0, x = 0, y = 0;
            for (int u = 1; u <= h; ++u)
            {
                for (int v = 1; v <= w; ++v)
                {
                    if (b[u][v] == '?' || b[u][v] == a[i + u - 1][j + v - 1])
                        continue;
                    ++cnt;
                    x = i + u - 1;
                    y = j + v - 1;
                }
            }
            if (cnt == 0)
            {
                ++s;
                for (int u = 1; u <= h; ++u)
                    for (int v = 1; v <= w; ++v)
                        if (b[u][v] != '?')
                            --d[i + u - 1][j + v - 1];
            }
            else if (cnt == 1)
                ++d[x][y];
        }
    }
    int ans = d[1][1];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            ans = max(ans, d[i][j]);
    cout << s + ans << "\n";
}
