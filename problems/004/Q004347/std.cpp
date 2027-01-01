#include <bits/stdc++.h>
using namespace std;
long long a[200010], l, r, p;
long long count_pos(long long t, long long k)
{
    if (k > (p - 1) / l)
        return 0;
    long long h = k * l, w = min(l, p - h);
    return t / p * w + min(w, max(0LL, t % p - h));
}
int main()
{
    int n;
    cin >> n >> l >> r;
    p = l + r;
    long long s = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s ^= a[i] % p / l;
    }
    for (int i = 1; i <= n; ++i)
    {
        long long x = a[i], k = x % p / l;
        if (x < l)
            continue;
        ans += count_pos(x - l + 1, k ^ s) - count_pos(max(0LL, x - r), k ^ s);
    }
    cout << ans;
}
