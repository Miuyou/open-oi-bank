#include <bits/stdc++.h>
using namespace std;
int a[200010], h[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int k = n - m;
    h[1] = a[m + 1];
    for (int j = 2; j <= k; ++j)
        h[j] = max(h[j - 1], a[m + j]);
    long long l = 0, e = 0, r = 0;
    int p = 0, q = 0, x = a[m];
    for (int i = m; i >= 1; --i)
    {
        x = max(x, a[i]);
        while (p < k && h[p + 1] < x)
            ++p;
        while (q < k && h[q + 1] <= x)
            ++q;
        l += p;
        e += q - p;
        r += k - q;
    }
    cout << l << " " << e << " " << r;
}
