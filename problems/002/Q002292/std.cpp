#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
long long l[N], r[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long f = l[1] = a[1];
    for (int i = 2; i <= n; ++i)
    {
        f = max(0LL, f) + a[i];
        l[i] = max(l[i - 1], f);
    }
    f = r[n] = a[n];
    for (int i = n - 1; i >= 1; --i)
    {
        f = max(0LL, f) + a[i];
        r[i] = max(r[i + 1], f);
    }
    long long ans = l[1] + r[k + 2];
    for (int i = 2; i + k < n; ++i)
        ans = max(ans, l[i] + r[i + k + 1]);
    cout << ans;
}
