#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
int a[N][N];
long long b[N][N];
int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};
int main()
{
    int n, m;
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
            int k = 0;
            for (int d = 0; d < 4; ++d)
            {
                int x = i + dx[d], y = j + dy[d];
                if (x >= 1 && x <= n && y >= 1 && y <= m && a[x][y] < a[i][j])
                    k++;
            }
            int t = a[i][j] / (k + 1);
            b[i][j] += a[i][j] - k * t;
            for (int d = 0; d < 4; ++d)
            {
                int x = i + dx[d], y = j + dy[d];
                if (x >= 1 && x <= n && y >= 1 && y <= m && a[x][y] < a[i][j])
                    b[x][y] += t;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            printf("%lld%c", b[i][j], j == m ? '\n' : ' ');
    }
}
