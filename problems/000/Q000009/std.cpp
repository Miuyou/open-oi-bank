#include <bits/stdc++.h>
using namespace std;
const int N = 1800 + 10;
int c[N], w[N];
long long f[N][N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> w[i];
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            f[l][r] = min(f[l + 1][r] + w[l], f[l][r - 1] + w[r]);
            if (c[l] == c[r])
                f[l][r] = min(f[l][r], f[l + 1][r - 1]);
        }
    }
    cout << f[1][n] << '\n';
}
