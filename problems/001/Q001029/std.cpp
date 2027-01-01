#include <bits/stdc++.h>
using namespace std;
int a[200005], b[200005], h[200005];
int main()
{
    int n, m, k, t;
    cin >> n >> m >> k >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= m; ++i)
        cin >> h[i];
    while (k--)
    {
        int i, j;
        cin >> i >> j;
        a[i] = max(a[i], h[j]);
    }
    int cnt = 0;
    bool linknow = !t;
    for (int i = 1; i <= n; ++i)
    {
        if (b[i] < a[i])
            ++cnt;
        if (t < b[i])
            linknow = true;
    }
    cout << cnt << ' ' << (cnt > 0 || linknow);
}
