#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
bool a[N], b[N];
int main()
{
    int n, m, k, h = 0;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a[x] = true;
        h = max(h, x);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        b[x] = true;
        h = max(h, x);
    }
    for (int d = h; d >= 1; --d)
    {
        int u = 0, v = 0, w = 0;
        for (int i = d; i <= h; i += d)
        {
            u += a[i];
            v += b[i];
            w += a[i] || b[i];
        }
        if (u >= k && v >= k && w >= 2 * k)
        {
            cout << d;
            return 0;
        }
    }
    cout << 0;
}
