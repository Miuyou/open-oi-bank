#include <bits/stdc++.h>
using namespace std;
long long f[2][4005];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    f[1][0] = 1 % m;
    for (int i = 1; i < n; ++i)
    {
        int a = i & 1, b = a ^ 1;
        fill(f[b], f[b] + i + 1, 0LL);
        for (int j = 0; j < i; ++j)
        {
            f[b][j + 1] += f[a][j];
            if (j)
                f[b][j - 1] += j * f[a][j];
            f[b][j] += (i - j) * f[a][j];
        }
        for (int j = 0; j <= i; ++j)
            f[b][j] %= m;
    }
    cout << f[n & 1][k];
}
