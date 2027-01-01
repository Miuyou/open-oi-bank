#include <bits/stdc++.h>
using namespace std;
const int N = 1800 + 10;
int d[N], w[N];
long long f[N][N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> d[i] >> w[i];
    for (int len = 1; len <= n; ++len)
    {
        int t = n - len + 1;
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            long long x = f[l + 1][r] + (t <= d[l] ? w[l] : 0);
            long long y = f[l][r - 1] + (t <= d[r] ? w[r] : 0);
            f[l][r] = max(x, y);
        }
    }
    cout << f[1][n] << '\n';
}
