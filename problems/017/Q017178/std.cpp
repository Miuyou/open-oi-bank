#include <bits/stdc++.h>
using namespace std;
const int N = 410;
int c[N], a[N], b[N];
long long f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> a[i] >> b[i];
    for (int d = 0; d < n; ++d)
        for (int l = 1, r = 1 + d; r <= n; ++l, ++r)
        {
            f[l][r] = f[l + 1][r] + a[l] + b[l];
            for (int k = l + 1; k <= r; ++k)
                if (c[l] == c[k])
                    f[l][r] = min(f[l][r], f[l + 1][k - 1] + f[k][r] - a[k] + a[l]);
        }
    cout << f[1][n];
}
