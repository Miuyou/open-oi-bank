#include <bits/stdc++.h>
using namespace std;
long long a[100010];
int main()
{
    int n, k = 0;
    long long s = 0, p = 0, q = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s += a[i];
        p += a[i] * i;
        q += a[i] * i * i;
    }
    long long ans = q;
    for (int i = 1; i < n; ++i)
    {
        long long x = a[n - i + 1];
        q += 2 * p + s - (1LL * (n + 1) * (n + 1) - 1) * x;
        p += s - n * x;
        if (q < ans)
        {
            ans = q;
            k = i;
        }
    }
    cout << ans << " " << k;
}
