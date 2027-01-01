#include <bits/stdc++.h>
using namespace std;
int a[4010], b[2010], f[4010][2010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= k; ++j)
        cin >> b[j];
    fill(f[0] + 1, f[0] + k + 1, 2100000000);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= k; ++j)
        {
            f[i][j] = min(f[i - 1][j], f[max(0, i - 2)][j - 1] + abs(a[i] - b[j]));
        }
    }
    cout << f[n][k];
}
