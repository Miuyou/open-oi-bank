#include <bits/stdc++.h>
using namespace std;
const int N = 310;
long long f[N][10010];
int w[N], v[N], ans[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i] >> v[i];
        for (int j = 0; j <= c; ++j)
        {
            f[i][j] = f[i - 1][j];
            if (j >= w[i])
                f[i][j] = max(f[i][j], f[i - 1][j - w[i]] + v[i]);
        }
    }
    cout << f[n][c] << "\n";
    int k = 0;
    for (int i = n; i >= 1; --i)
    {
        if (f[i][c] == f[i - 1][c])
            continue;
        ans[++k] = i;
        c -= w[i];
    }
    cout << k;
    for (int i = k; i >= 1; --i)
        cout << " " << ans[i];
}
