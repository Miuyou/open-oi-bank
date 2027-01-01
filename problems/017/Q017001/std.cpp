#include <bits/stdc++.h>
using namespace std;
const int N = 40010;
const long long inf = 1LL << 60;
long long f[N][256];
int main()
{
    int n, k;
    cin >> n >> k;
    int m = 1 << k;
    fill(f[0] + 1, f[0] + m, -inf);
    for (int i = 1; i <= n; ++i)
    {
        int l, c, w;
        cin >> l >> c >> w;
        int b = 1 << (c - 1);
        copy(f[i - 1], f[i - 1] + m, f[i]);
        for (int s = 0; s < m; ++s)
            if (f[l - 1][s] != -inf)
                f[i][s | b] = max(f[i][s | b], f[l - 1][s] + w);
    }
    if (f[n][m - 1] == -inf)
        cout << "Impossible";
    else
        cout << f[n][m - 1];
}
