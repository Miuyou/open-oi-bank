#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1000000000000000000LL;
int a[N][2], c[N];
long long f[N][2];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i][0] >> a[i][1] >> c[i];
    f[1][1] = c[1];
    for (int i = 2; i <= n; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            f[i][j] = inf;
            for (int k = 0; k < 2; ++k)
            {
                if (f[i - 1][k] == inf)
                    continue;
                if (a[i - 1][k] > a[i][j] || a[i - 1][k ^ 1] >= a[i][j ^ 1])
                    continue;
                f[i][j] = min(f[i][j], f[i - 1][k] + j * c[i]);
            }
        }
    }
    long long ans = min(f[n][0], f[n][1]);
    cout << (ans == inf ? -1 : ans);
}
