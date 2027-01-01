#include <bits/stdc++.h>
using namespace std;
long long a[200010], b;
int value(long long x)
{
    if (b & 1)
        return x % 2;
    x %= b + 1;
    if (x == b)
        return 2;
    return x % 2;
}
int main()
{
    int n, s = 0, ans = 0;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s ^= value(a[i]);
    }
    for (int i = 1; i <= n; ++i)
    {
        int t = s ^ value(a[i]);
        for (long long x = 1; x <= a[i];)
        {
            if (value(a[i] - x) == t)
                ++ans;
            if (x > a[i] / b)
                break;
            x *= b;
        }
    }
    cout << ans;
}
