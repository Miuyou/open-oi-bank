#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
int pos[N], nxt[N], a[500010];
int main()
{
    int n, m = 0, u = 0, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        int x = a[i];
        m = max(m, x);
        if (!pos[x])
            pos[x] = i;
        else if (!nxt[x])
            nxt[x] = i;
    }
    long long ans = LLONG_MAX;
    for (int d = 1; d <= m; ++d)
    {
        int x = 0, y = 0;
        for (int j = d; j <= m; j += d)
            if (pos[j])
            {
                if (x)
                {
                    y = pos[j];
                    break;
                }
                x = pos[j];
                if (nxt[j])
                {
                    y = nxt[j];
                    break;
                }
            }
        if (!y)
            continue;
        if (x > y)
            swap(x, y);
        long long t = 1LL * a[x] * a[y] / d;
        if (t < ans || (t == ans && tie(x, y) < tie(u, v)))
        {
            ans = t;
            u = x;
            v = y;
        }
    }
    cout << ans << " " << u << " " << v;
}
