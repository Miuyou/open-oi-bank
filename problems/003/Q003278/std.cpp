#include <bits/stdc++.h>
using namespace std;
const int N = 1505;
long long a[N], b[N], f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= m; ++j)
        cin >> b[j];
    memset(f, 0x3f, sizeof f);
    f[1][1] = abs(a[1] - b[1]);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (i == 1 && j == 1)
                continue;
            f[i][j] = min({f[i - 1][j], f[i][j - 1], f[i - 1][j - 1]}) + abs(a[i] - b[j]);
        }
    }
    cout << f[n][m];
}
