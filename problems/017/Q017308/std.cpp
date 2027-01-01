#include <bits/stdc++.h>
using namespace std;
int a[18], b[18];
long long f[1 << 18];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> a[i] >> b[i];
    int m = (1 << n) - 1;
    for (int s = 1; s <= m; ++s)
    {
        long long p = 1LL << (__builtin_popcount(s) - 1), x = 0, y = 0;
        for (int i = 0; i < n; ++i)
            if (s >> i & 1)
            {
                int t = s ^ (1 << i);
                x = max(x, p * a[i] + f[t]);
                y = max(y, p * b[i] + f[t]);
            }
        f[s] = x + y;
    }
    cout << f[m];
}
