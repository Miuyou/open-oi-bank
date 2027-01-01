#include <bits/stdc++.h>
using namespace std;
const int N = 1505;
const int mod = 1000000007;
int l[N][N], r[N][N], u[N][N], d[N][N];
char a[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '*')
            {
                l[i][j] = l[i][j - 1] + 1;
                u[i][j] = u[i - 1][j] + 1;
            }
    long long ans = 0;
    for (int i = n; i >= 1; --i)
        for (int j = m; j >= 1; --j)
            if (a[i][j] == '*')
            {
                r[i][j] = r[i][j + 1] + 1;
                d[i][j] = d[i + 1][j] + 1;
                long long x = (l[i][j] - 1) * (r[i][j] - 1);
                long long y = (u[i][j] - 1) * (d[i][j] - 1);
                ans = (ans + x * y) % mod;
            }
    cout << ans;
}
