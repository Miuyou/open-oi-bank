#include <bits/stdc++.h>
using namespace std;
const int N = 500 + 10;
bool f[N][N];
int ans[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        f[x][y] = true;
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            if (!f[i][k])
                continue;
            for (int j = 1; j <= n; ++j)
                f[i][j] |= f[k][j];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        int l = 1, r = n;
        for (int j = 1; j <= n; ++j)
        {
            if (f[j][i])
                l++;
            if (f[i][j])
                r--;
        }
        for (int j = l; j <= r; ++j)
            ans[j]++;
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << " ";
}
