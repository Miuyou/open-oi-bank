#include <bits/stdc++.h>
using namespace std;
const int N = 1800 + 10;
int a[N];
long long f[N][N];

int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int len = n - 1; len >= 1; --len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            f[l][r] = -(1LL << 60);
            if (l > 1)
                f[l][r] = max(f[l][r], abs(a[l - 1] - a[r]) - f[l - 1][r]);
            if (r < n)
                f[l][r] = max(f[l][r], abs(a[l] - a[r + 1]) - f[l][r + 1]);
        }
    }
    cout << f[s][s] << '\n';
}
