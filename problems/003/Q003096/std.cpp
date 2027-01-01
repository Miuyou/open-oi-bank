#include <bits/stdc++.h>
using namespace std;
long long f[1610][1610];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    f[0][0] = 1;
    for (int j = 1; j <= n; ++j)
        for (int i = 0; i <= j; ++i)
        {
            long long x = i ? f[i - 1][j] : 0;
            long long y = j > i ? f[i][j - 1] : 0;
            f[i][j] = min(k, x + y);
        }
    if (k > f[n][n])
    {
        cout << "-1\n";
        return 0;
    }
    int i = n, j = n;
    while (j)
    {
        long long t = i ? f[i - 1][j] : 0;
        if (k <= t)
        {
            cout << '(';
            --i;
        }
        else
        {
            cout << ')';
            k -= t;
            --j;
        }
    }
    cout << "\n";
}
