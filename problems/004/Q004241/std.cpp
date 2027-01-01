#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long f[305][305];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        f[i][i] = 1;
    while (q--)
    {
        char op;
        int x, y;
        scanf(" %c%d%d", &op, &x, &y);
        if (op == '?')
        {
            printf("%lld\n", f[x][y]);
            continue;
        }
        for (int i = 1; i <= x; ++i)
            for (int j = y; j <= n; ++j)
                f[i][j] = (f[i][j] + f[i][x] * f[y][j]) % mod;
    }
}
