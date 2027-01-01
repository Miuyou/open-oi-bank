#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int a[N], b[N], c[200010];
int main()
{
    int n, m, p, q;
    cin >> n >> m >> p >> q;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    for (int i = 1; i <= p; ++i)
        cin >> b[i];
    for (int i = 1; i <= q; ++i)
        cin >> c[i];
    int ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x = b[1] - a[i];
        if (x < 1 || x + a[m] > n)
            continue;
        bool ok = true;
        for (int j = 1; j <= m; ++j)
        {
            if (binary_search(c + 1, c + q + 1, x + a[j]))
            {
                ok = false;
                break;
            }
        }
        for (int j = 1; j <= p && ok; ++j)
            if (!binary_search(a + 1, a + m + 1, b[j] - x))
                ok = false;
        if (ok)
            ++ans;
    }
    cout << ans;
}
