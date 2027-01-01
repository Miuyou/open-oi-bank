#include <bits/stdc++.h>
using namespace std;
const int N = 410;
long long a[N], f[N][N];
int c[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> c[i];
    for (int i = 1; i < n; ++i)
        f[i][i + 1] = 1LL << 60;
    for (int d = 2; d < n; ++d)
        for (int l = 1, r = 1 + d; r <= n; ++l, ++r)
        {
            f[l][r] = -1;
            if (c[l] == c[r] && (l != 1 || r != n))
                continue;
            for (int k = l + 1; k < r; ++k)
            {
                long long v = abs(a[l] + a[k] + a[r]);
                f[l][r] = max(f[l][r], min({v, f[l][k], f[k][r]}));
            }
        }
    cout << f[1][n];
}
