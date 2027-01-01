#include <bits/stdc++.h>
using namespace std;
const int N = 1210;
int l[N][N], r[N][N], u[N][N], d[N][N];
char a[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (a[i] + 1);
        for (int j = 1; j <= m; ++j)
        {
            if (a[i][j] == '.')
                continue;
            l[i][j] = l[i][j - 1] + 1;
            u[i][j] = u[i - 1][j] + 1;
        }
    }
    int ans = -1, cnt = 0;
    for (int i = n; i >= 1; --i)
    {
        for (int j = m; j >= 1; --j)
        {
            if (a[i][j] == '#')
            {
                r[i][j] = r[i][j + 1] + 1;
                d[i][j] = d[i + 1][j] + 1;
                continue;
            }
            int k = min({l[i][j - 1], r[i][j + 1], u[i - 1][j], d[i + 1][j]});
            if (k > ans)
            {
                ans = k;
                cnt = 1;
            }
            else if (k == ans)
                cnt++;
        }
    }
    cout << ans << " " << cnt;
}
