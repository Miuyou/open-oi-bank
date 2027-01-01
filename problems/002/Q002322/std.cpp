#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int a[N][N];
long long f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    for (int i = n; i >= 1; --i)
    {
        for (int j = m; j >= 1; --j)
        {
            long long t = 1;
            if (i < n && j < m)
                t = min(f[i + 1][j], f[i][j + 1]);
            else if (i < n)
                t = f[i + 1][j];
            else if (j < m)
                t = f[i][j + 1];
            f[i][j] = max(1LL, t - a[i][j]);
        }
    }
    cout << f[1][1];
}
