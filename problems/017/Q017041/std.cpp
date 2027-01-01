#include <bits/stdc++.h>
using namespace std;
long long f[200010];
int main()
{
    int k, d, q;
    cin >> k >> d >> q;
    for (int i = 1; i <= k; ++i)
    {
        int a, b;
        cin >> a >> b;
        f[i] = min(f[i - 1] + a, f[i / 2] + b);
    }
    while (q--)
    {
        long long x, t = 0;
        cin >> x;
        if (x > k)
            t = (x - k + d - 1) / d;
        cout << t + f[x - t * d] << '\n';
    }
}
