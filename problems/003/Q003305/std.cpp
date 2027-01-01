#include <bits/stdc++.h>
using namespace std;
const int N = 155;
long long a[N], f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    if (n % 2)
    {
        cout << -1;
        return 0;
    }
    for (int len = 4; len <= n; len += 2)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = 1LL << 60;
            for (int i = l + 1; i < r - 1; i += 2)
            {
                for (int j = i + 1; j < r; j += 2)
                {
                    long long w = abs(a[l] + a[j] - a[i] - a[r]);
                    f[l][r] = min(f[l][r], f[l][i] + f[i][j] + f[j][r] + w);
                }
            }
        }
    }
    cout << f[1][n];
}
