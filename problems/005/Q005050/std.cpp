#include <bits/stdc++.h>
using namespace std;
int a[400010];
int main()
{
    int n;
    long long x, s = 0;
    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i + n] = a[i];
        s += a[i];
    }
    x %= s;
    if (!x)
    {
        cout << n;
        return 0;
    }
    int ans = 0, r = 1;
    s = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (s < x)
            s += a[r++];
        ans += s == x;
        s -= a[i];
    }
    cout << ans;
}
