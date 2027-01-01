#include <bits/stdc++.h>
using namespace std;
long long n, m, k;
long long get(long long x)
{
    long long p = min(n, x / m), ans = p * m;
    for (long long i = p + 1, j; i <= n && i <= x; i = j + 1)
    {
        long long t = x / i;
        j = min(n, x / t);
        ans += (j - i + 1) * t;
    }
    return ans;
}
int main()
{
    cin >> n >> m >> k;
    long long l = 1, r = n * m;
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (get(mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << " " << get(l) - get(l - 1);
}
