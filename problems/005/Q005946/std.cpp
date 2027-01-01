#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
long long f[N];
int main()
{
    int l, r, k;
    cin >> l >> r >> k;
    long long ans = 0;
    for (int i = r; i >= 2; --i)
    {
        long long n = r / i - (l - 1) / i;
        if (!n)
            continue;
        long long t = min(n - 1, 1LL * k / i);
        f[i] = t * n - t * (t + 1) / 2;
        for (int j = i + i; j <= r; j += i)
            f[i] -= f[j];
        ans += f[i];
        if (i >= l)
            ans -= t;
    }
    cout << ans;
}
