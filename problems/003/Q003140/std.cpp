#include <bits/stdc++.h>
using namespace std;
long long f[3][5010];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    f[0][0] = 1 % m;
    for (int i = 2; i <= n; ++i)
    {
        f[i % 3][0] = 0;
        for (int j = 1; j <= k; ++j)
            f[i % 3][j] = (i - 1) * (f[(i - 2) % 3][j - 1] + f[(i - 1) % 3][j]) % m;
    }
    cout << f[n % 3][k] << "\n";
}
