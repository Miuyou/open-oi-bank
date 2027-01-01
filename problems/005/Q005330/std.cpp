#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m;
char a[N][N];
int l[N][N], r[N][N], u[N][N], v[N][N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '#')
            {
                l[i][j] = l[i - 1][j - 1] + 1;
                r[i][j] = r[i - 1][j + 1] + 1;
            }
    int best = 0, ans = 0;
    for (int i = n; i >= 1; --i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '#')
            {
                u[i][j] = u[i + 1][j - 1] + 1;
                v[i][j] = v[i + 1][j + 1] + 1;
                int t = min({l[i][j], r[i][j], u[i][j], v[i][j]}) - 1;
                ans += t;
                best = max(best, t);
            }
    cout << best << " " << ans;
}
