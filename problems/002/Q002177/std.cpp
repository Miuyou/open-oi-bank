#include <bits/stdc++.h>
using namespace std;
long long a[5010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    sort(a + 1, a + n + 1);
    long long x = 0, y = 0, z = 0;
    for (int i = 1; i <= n - 2; ++i)
    {
        int p = i + 2, q = p, t = p;
        for (int j = i + 1; j < n; ++j)
        {
            long long v = a[i] * a[i] + a[j] * a[j];
            p = max(p, j + 1);
            while (p <= n && a[p] * a[p] < v)
                ++p;
            q = max(q, p);
            while (q <= n && a[q] * a[q] <= v)
                ++q;
            t = max(t, q);
            while (t <= n && a[t] < a[i] + a[j])
                ++t;
            x += p - j - 1;
            y += q - p;
            z += t - q;
        }
    }
    cout << x << " " << y << " " << z << "\n";
}
