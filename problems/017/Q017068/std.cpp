#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
long long a[N], f[N];
int main()
{
    int n, m, c;
    cin >> n >> m >> c;
    const long long inf = 1LL << 60;
    for (int r = 1; r <= n; ++r)
    {
        cin >> a[r];
        f[r] = inf;
        long long s = 0, q = 0;
        for (int l = r; l >= 1; --l)
        {
            s += a[l];
            q += a[l] * a[l];
            int t = r - l + 1;
            if (t < m || f[l - 1] == inf)
                continue;
            long long v = (2 * s + t) / (2 * t);
            f[r] = min(f[r], f[l - 1] + c + q - 2 * s * v + t * v * v);
        }
    }
    cout << f[n];
}
