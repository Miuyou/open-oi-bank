#include <bits/stdc++.h>
using namespace std;
const int N = 360, M = 14010;
int a[N], c[N], f[M], g[M];
int main()
{
    int n, b = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> c[i], b += c[i];
    for (int i = 0; i <= 2 * b; ++i)
        f[i] = b + 1;
    f[b] = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j <= 2 * b; ++j)
            g[j] = b + 1;
        for (int x = -b; x <= b; ++x)
        {
            int v = f[x + b];
            if (v > b)
                continue;
            g[x + b] = min(g[x + b], v + c[i]);
            int y = x + a[i];
            if (abs(y) <= b)
                g[y + b] = min(g[y + b], v + abs(y));
        }
        for (int j = 0; j <= 2 * b; ++j)
            f[j] = g[j];
    }
    cout << f[b];
}
