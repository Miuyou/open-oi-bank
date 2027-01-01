#include <bits/stdc++.h>
using namespace std;

long long a[45], b[45], f[45][45];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    for (int i = n; i >= 1; --i)
        for (int j = 1; j <= k; ++j)
        {
            long long u = f[i + 1][j], v = 2 * f[i + 2][j - 1];
            long long w = 1LL << (n - i);
            f[i][j] = max(u, v + w * a[i]) + max(u, v + w * b[i]);
        }
    cout << f[1][k];
}
