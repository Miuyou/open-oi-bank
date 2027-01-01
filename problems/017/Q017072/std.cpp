#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[4010][2010];
int main()
{
    int n, k, pre = 0;
    cin >> n >> k;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        for (int j = 0; j <= k; ++j)
        {
            if (b)
                f[i][j] = f[i - 1][j];
            if (i >= 2 && j && a != pre)
                f[i][j] = (f[i][j] + f[i - 2][j - 1]) % mod;
        }
        pre = a;
    }
    cout << f[n][k];
}
