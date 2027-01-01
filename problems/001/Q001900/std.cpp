#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[N], pre[N], suf[N];
int main()
{
    int n, id = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i < n; ++i)
        pre[i] = gcd(pre[i - 1], a[i + 1] - a[i]);
    for (int i = n - 1; i; --i)
        suf[i] = gcd(suf[i + 1], a[i + 1] - a[i]);
    long long w = a[n] - a[1], ans = w / pre[n - 1] + 1 - n;
    for (int i = 2; i < n; ++i)
    {
        long long g = gcd(gcd(pre[i - 2], suf[i + 1]), a[i + 1] - a[i - 1]);
        long long cnt = w / g + 2 - n;
        if (cnt < ans)
        {
            ans = cnt;
            id = i;
        }
    }
    cout << ans << ' ' << id;
}
