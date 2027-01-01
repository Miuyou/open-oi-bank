#include <bits/stdc++.h>
using namespace std;
long long s[200010];
int main()
{
    int n;
    long long k, x;
    cin >> n >> k >> x;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        s[i] = s[i - 1] + a;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t = max(0LL, x - s[n] + s[i - 1]);
        ans += max(0LL, k - (t + s[n] - 1) / s[n]);
    }
    cout << ans;
}
