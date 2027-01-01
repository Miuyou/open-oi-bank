#include <bits/stdc++.h>
using namespace std;
int a[20], f[1 << 20];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    int m = (1 << n) - 1;
    fill(f + 1, f + m + 1, INT_MAX);
    for (int s = 0; s < m; ++s)
        if (f[s] < INT_MAX)
        {
            long long sum = 0;
            for (int i = 0; i < n; ++i)
                if (s >> i & 1)
                    sum += a[i];
            for (int i = 0; i < n; ++i)
                if (!(s >> i & 1))
                {
                    if (sum + a[i] < l || sum + a[i] > r)
                        continue;
                    int t = s | (1 << i);
                    int v = i - __builtin_popcount(s & ((1 << i) - 1));
                    f[t] = min(f[t], f[s] + v);
                }
        }
    cout << (f[m] < INT_MAX ? f[m] : -1);
}
