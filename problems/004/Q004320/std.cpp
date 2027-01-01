#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int bit[N];
long long a[N], b[N];
int main()
{
    int n, m = 0;
    long long s = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (i & 1)
            s ^= a[i];
    }
    for (int i = 1; i <= n; i += 2)
    {
        long long d = (a[i] ^ s) - a[i];
        if (d > 0)
            b[++m] = d;
        if (d < 0)
            ans += (i + 1) / 2;
    }
    sort(b + 1, b + m + 1);
    m = unique(b + 1, b + m + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
    {
        if (i & 1)
        {
            long long d = (a[i] ^ s) - a[i];
            if (d <= 0)
                continue;
            int j = lower_bound(b + 1, b + m + 1, d) - b;
            for (; j <= m; j += j & -j)
                ++bit[j];
        }
        else
        {
            int j = upper_bound(b + 1, b + m + 1, a[i]) - b - 1;
            for (; j; j -= j & -j)
                ans += bit[j];
        }
    }
    cout << ans;
}
