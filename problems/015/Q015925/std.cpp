#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 200000;
int g[N], b[N], h[N], p[N], cnt[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> g[i];
    for (int i = 1; i < n; ++i)
        cin >> b[i];
    for (int i = 2; i <= M; ++i)
    {
        if (!p[i])
        {
            for (int j = i; j <= M; j += i)
                p[j] = i;
        }
        cnt[i] = cnt[i / p[i]] + 1;
    }
    h[n] = cnt[g[n]];
    for (int i = n - 1; i >= 1; --i)
    {
        g[i] = gcd(g[i], g[i + 1]);
        h[i] = min(cnt[g[i]], h[i + 1] - b[i]);
    }
    if (h[1] < 0)
    {
        cout << -1;
        return 0;
    }
    int x = 1;
    for (int i = 1; i <= n; ++i)
    {
        int y = g[i] / x;
        while (cnt[x] < h[i])
        {
            x *= p[y];
            y /= p[y];
        }
        cout << x << " ";
    }
}
