#include <bits/stdc++.h>
using namespace std;
const int N = 310;
long long x[N], y[N], f[N][N];
long long area(int l, int k, int r)
{
    return abs((x[k] - x[l]) * (y[r] - y[l]) - (x[r] - x[l]) * (y[k] - y[l]));
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> y[i];
    for (int len = 2; len < n; ++len)
    {
        for (int l = 1; l + len <= n; ++l)
        {
            int r = l + len;
            f[l][r] = 1LL << 60;
            for (int k = l + 1; k < r; ++k)
                f[l][r] = min(f[l][r], max({f[l][k], f[k][r], area(l, k, r)}));
        }
    }
    cout << f[1][n];
}
