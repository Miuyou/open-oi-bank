#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, f[40][N];
long long s[40][N];
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> f[0][i];
    for (int i = 1; i <= n; ++i)
        cin >> s[0][i];
    for (int i = 1; i < 40; ++i)
        for (int x = 1; x <= n; ++x)
        {
            int y = f[i - 1][x];
            f[i][x] = f[i - 1][y];
            s[i][x] = s[i - 1][x] + s[i - 1][y];
        }
    while (q--)
    {
        int x;
        long long k, ans = 0;
        cin >> x >> k;
        for (int i = 0; i < 40; ++i)
            if (k >> i & 1)
            {
                ans += s[i][x];
                x = f[i][x];
            }
        cout << x << " " << ans << "\n";
    }
}
