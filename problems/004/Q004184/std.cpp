#include <bits/stdc++.h>
using namespace std;
long long f[3][5010];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    f[0][0] = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        int x = i % 3, y = (i + 2) % 3, z = (i + 1) % 3;
        f[x][0] = 0;
        for (int j = 1; j <= k; ++j)
            f[x][j] = (j * f[y][j] + (i - 1) * f[z][j - 1]) % m;
    }
    cout << f[n % 3][k];
}
