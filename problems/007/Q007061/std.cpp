#include <bits/stdc++.h>
using namespace std;
const int N = 2005, M = 105;
long long f[N][M], c[N][M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> c[i][j];
    for (int i = 1; i <= n; ++i)
    {
        long long pre = 4000000000000000000LL;
        for (int j = 1; j <= m; ++j)
        {
            pre = min(pre, f[i - 1][j]);
            f[i][j] = pre + c[i][j];
        }
    }
    cout << *min_element(f[n] + 1, f[n] + m + 1) << '\n';
}
