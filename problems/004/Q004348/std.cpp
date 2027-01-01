#include <bits/stdc++.h>
using namespace std;
long long a[200010];
long long value(long long x)
{
    while (x & 1)
        x /= 2;
    return x / 2;
}
int main()
{
    int n, ans = 0;
    long long s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s ^= value(a[i]);
    }
    if (s)
    {
        for (int i = 1; i <= n; ++i)
            if ((s ^ value(a[i])) < (a[i] + 1) / 2)
                ++ans;
    }
    cout << ans;
}
