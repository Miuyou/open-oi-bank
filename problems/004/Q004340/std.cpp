#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long x[N], v[N], g[N], a[N];
int main()
{
    int n;
    cin >> n;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        int m;
        cin >> m;
        for (int j = 1; j <= m; ++j)
            cin >> a[j];
        for (int j = m; j >= 1; --j)
            if (a[j])
            {
                x[i] = a[j];
                v[i] = g[i];
                g[i] = x[i] - (x[i] <= v[i]);
            }
        s ^= g[i];
    }
    int ans = 0, id = 0;
    long long d = 0;
    for (int i = 1; i <= n; ++i)
        if (x[i])
        {
            long long t = g[i] ^ s;
            long long y = t == v[i] ? 0 : t + (t < v[i]);
            if (y < x[i])
            {
                ++ans;
                if (!id)
                    id = i, d = x[i] - y;
            }
        }
    cout << ans << " " << id << " " << d;
}
