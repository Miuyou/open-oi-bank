#include <bits/stdc++.h>
using namespace std;
const int P = 998244353;
int a[200010];
long long inv(long long x)
{
    long long r = 1;
    for (int y = P - 2; y; y >>= 1)
    {
        if (y & 1)
            r = r * x % P;
        x = x * x % P;
    }
    return r;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    int l = k, r = k;
    while (l > 1 && a[l - 1] == a[k])
        --l;
    while (r < n && a[r + 1] == a[k])
        ++r;
    long long ans = 1;
    for (int i = 1, j; i <= n; i = j + 1)
    {
        j = i;
        while (j < n && a[j + 1] == a[i])
            ++j;
        if (a[i] == a[k])
            continue;
        int len = j < l ? r - i + 1 : j - l + 1;
        ans = (ans + (j - i + 1) * inv(len)) % P;
    }
    cout << ans;
}
