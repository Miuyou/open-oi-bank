#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[50010][3];
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    f[0][0] = 1;
    while (n--)
    {
        int a;
        cin >> a;
        for (int j = a; j <= m; ++j)
            for (int t = 0; t < 3; ++t)
                f[j][t] = (f[j][t] + f[j - a][(t + 2) % 3]) % mod;
    }
    cout << f[m][r];
}
