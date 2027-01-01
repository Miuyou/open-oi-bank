#include <bits/stdc++.h>
using namespace std;
const int N = 1800 + 10;
int a[N];
long long f[N][N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            f[l][r] = abs(a[l] - a[r]) + min(f[l + 1][r], f[l][r - 1]);
        }
    }
    cout << f[1][n] << '\n';
}
