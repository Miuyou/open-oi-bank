#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
int x[N];
long long f[N][N], g[N][N];
int main()
{
    int n, s;
    cin >> n >> s;
    x[0] = x[n + 1] = s;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = min(abs(x[l - 1] - x[l]) + f[l + 1][r], abs(x[l - 1] - x[r]) + g[l][r - 1]);
            g[l][r] = min(abs(x[r + 1] - x[l]) + f[l + 1][r], abs(x[r + 1] - x[r]) + g[l][r - 1]);
        }
    }
    cout << f[1][n];
}
