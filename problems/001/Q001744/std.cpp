#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
char a[N][N];
int h[N][N], w[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= m; ++j)
        {
            h[i][j] = h[i - 1][j] + h[i][j - 1] - h[i - 1][j - 1] + (a[i][j] == '.' && a[i - 1][j] == '.');
            w[i][j] = w[i - 1][j] + w[i][j - 1] - w[i - 1][j - 1] + (a[i][j] == '.' && a[i][j - 1] == '.');
        }
    }
    while (q--)
    {
        int x, y, u, v;
        scanf("%d%d%d%d", &x, &y, &u, &v);
        int s = h[u][v] - h[x][v] - h[u][y - 1] + h[x][y - 1];
        s += w[u][v] - w[x - 1][v] - w[u][y] + w[x - 1][y];
        printf("%d\n", s);
    }
}
