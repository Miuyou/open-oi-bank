#include <bits/stdc++.h>
using namespace std;
long long f[20010];
int main()
{
    int n, m, k, b, a[510];
    cin >> n >> m >> k >> b;
    while (n--)
    {
        int w, c = 1000000000, s = 0;
        cin >> w;
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[j];
            s += a[j];
            if (j > k)
                s -= a[j - k];
            if (j >= k)
                c = min(c, s);
        }
        for (int j = b; j >= c; --j)
            f[j] = max(f[j], f[j - c] + w);
    }
    cout << f[b];
}
