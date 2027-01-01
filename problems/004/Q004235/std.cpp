#include <bits/stdc++.h>
using namespace std;
long long a[16][16];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
    long long last = 1, sign = 1;
    for (int k = 1; k < n; ++k)
    {
        int p = k;
        while (p <= n && !a[p][k])
            ++p;
        if (p > n)
        {
            cout << 0;
            return 0;
        }
        if (p != k)
        {
            swap(a[p], a[k]);
            sign = -sign;
        }
        for (int i = k + 1; i <= n; ++i)
        {
            for (int j = k + 1; j <= n; ++j)
            {
                __int128 v = (__int128)a[i][j] * a[k][k] - (__int128)a[i][k] * a[k][j];
                a[i][j] = v / last;
            }
        }
        last = a[k][k];
    }
    cout << sign * a[n][n];
}
