#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
char a[N][N];
int b[N], vis[2 * N * N], pos[2 * N * N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%s", a[i] + 1);
    int ans = 0, cnt = 0, t = 0;
    for (int l = 1; l <= n; ++l)
    {
        fill(b + 1, b + m + 1, 0);
        for (int r = l; r <= n; ++r)
        {
            ++t;
            int s = n * m;
            vis[s] = t;
            pos[s] = 0;
            for (int j = 1; j <= m; ++j)
            {
                b[j] += a[r][j] == 'B' ? 1 : -1;
                s += b[j];
                if (vis[s] != t)
                {
                    vis[s] = t;
                    pos[s] = j;
                    continue;
                }
                int area = (r - l + 1) * (j - pos[s]);
                if (area > ans)
                    ans = area, cnt = 1;
                else if (area == ans)
                    cnt++;
            }
        }
    }
    cout << ans << " " << cnt;
}
