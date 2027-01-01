#include <bits/stdc++.h>
using namespace std;
long long f[255][255];
int main()
{
    int n, l, r, m;
    cin >> n >> l >> r >> m;
    f[1][1] = 1 % m;
    for (int i = 2; i <= n; ++i)
    {
        for (int j = l; j; --j)
        {
            for (int k = r; k; --k)
                f[j][k] = (f[j - 1][k] + f[j][k - 1] + (i - 2) * f[j][k]) % m;
        }
    }
    cout << f[l][r];
}
