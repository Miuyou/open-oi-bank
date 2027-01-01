#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n, ans = 0;
    long long s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (i & 1)
            s ^= a[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i & 1)
            ans += (a[i] ^ s) < a[i];
        else
        {
            long long d = (a[i - 1] ^ s) - a[i - 1];
            if (d > 0 && d <= a[i])
                ++ans;
        }
    }
    cout << ans;
}
