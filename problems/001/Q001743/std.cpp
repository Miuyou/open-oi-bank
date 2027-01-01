#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
long long s[N][N], ans = -1;
int b[N][N], n, m, cnt;
void work(int h, int w)
{
    for (int i = h; i <= n; ++i)
    {
        for (int j = w; j <= m; ++j)
        {
            int x = i - h, y = j - w;
            if (b[i][j] - b[x][j] - b[i][y] + b[x][y])
                continue;
            long long v = s[i][j] - s[x][j] - s[i][y] + s[x][y];
            if (v > ans)
            {
                ans = v;
                cnt = 1;
            }
            else if (v == ans)
                cnt++;
        }
    }
}
int main()
{
    int h, w;
    cin >> n >> m >> h >> w;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            scanf("%d", &x);
            b[i][j] = b[i - 1][j] + b[i][j - 1] - b[i - 1][j - 1] + (x < 0);
            s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + max(0, x);
        }
    }
    work(h, w);
    if (h != w)
        work(w, h);
    cout << ans << " " << cnt;
}
