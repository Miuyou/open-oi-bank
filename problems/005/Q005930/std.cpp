#include <bits/stdc++.h>
using namespace std;
const int p[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
long long power(long long a, long long b, long long m)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = (__int128)ans * a % m;
        a = (__int128)a * a % m;
    }
    return ans;
}
bool prime(long long n)
{
    if (n < 2)
        return false;
    for (int a : p)
        if (n % a == 0)
            return n == a;
    long long d = n - 1;
    int k = 0;
    while (d % 2 == 0)
    {
        d /= 2;
        ++k;
    }
    for (int a : p)
    {
        long long x = power(a, d, n);
        if (x == 1 || x == n - 1)
            continue;
        for (int i = 1; i < k && x != n - 1; ++i)
            x = (__int128)x * x % n;
        if (x != n - 1)
            return false;
    }
    return true;
}
int main()
{
    int n, cnt = 0;
    cin >> n;
    long long ans = -1;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        if (prime(x) && prime(x + 2))
        {
            ++cnt;
            if (ans < 0 || ans > x)
                ans = x;
        }
    }
    cout << cnt << " " << ans;
}
