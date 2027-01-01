#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
int a[N];
long long f[N][N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int len = 3; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            for (int k = l + 1; k < r; ++k)
            {
                f[l][r] = max(f[l][r], f[l][k] + f[k][r] + 1LL * a[l] * a[r]);
            }
        }
    }
    cout << f[1][n] << '\n';
}
