#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[60][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int c, a, b;
        cin >> c >> a >> b;
        for (int s = 0; s < 2; ++s)
        {
            int v = s ^ c;
            f[0][2 * i + s] = 2 * (v ? b : a) + v;
        }
    }
    for (int j = 1; j < 60; ++j)
        for (int i = 2; i <= 2 * n + 1; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    while (q--)
    {
        int x, s;
        long long k;
        cin >> x >> s >> k;
        int u = 2 * x + s;
        for (int j = 0; j < 60; ++j)
            if (k >> j & 1)
                u = f[j][u];
        cout << u / 2 << " " << u % 2 << "\n";
    }
}
