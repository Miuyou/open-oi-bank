#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
int a[N][N];
int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            scanf("%d", &a[i][j]);
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            for (int d = 0; d < 4; ++d)
            {
                if (!(a[i][j] >> d & 1))
                    continue;
                int x = i + dx[d], y = j + dy[d];
                if (!(a[x][y] >> ((d + 2) % 4) & 1))
                    ans++;
            }
        }
    }
    cout << ans;
}
