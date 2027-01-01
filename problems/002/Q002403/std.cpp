#include <bits/stdc++.h>
using namespace std;
const int N = 210;
long long f[N][5010];
int w[N];
int main()
{
    int n, c;
    long long k;
    cin >> n >> c >> k;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    f[n + 1][0] = 1;
    for (int i = n; i >= 1; --i)
    {
        for (int j = 0; j <= c; ++j)
        {
            f[i][j] = f[i + 1][j];
            if (j >= w[i])
                f[i][j] = min(k, f[i][j] + f[i + 1][j - w[i]]);
        }
    }
    if (f[1][c] < k)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (f[i + 1][c] >= k)
            cout << "0";
        else
        {
            k -= f[i + 1][c];
            c -= w[i];
            cout << "1";
        }
    }
}
