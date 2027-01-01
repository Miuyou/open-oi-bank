#include <bits/stdc++.h>
using namespace std;
long long a[185][185];
int main()
{
    int n;
    long long m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            cin >> a[i][j];
            a[i][j] = (a[i][j] % m + m) % m;
        }
    }
    long long ans = 1 % m;
    for (int j = 1; j <= n; ++j)
    {
        for (int i = j + 1; i <= n; ++i)
        {
            while (a[i][j])
            {
                long long t = a[j][j] / a[i][j];
                for (int k = j; k <= n; ++k)
                    a[j][k] = (a[j][k] - t * a[i][k] % m + m) % m;
                swap(a[j], a[i]);
                ans = (m - ans) % m;
            }
        }
        ans = ans * a[j][j] % m;
    }
    cout << ans;
}
