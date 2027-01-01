#include <bits/stdc++.h>
using namespace std;
int a[200010], n, k, d;
bool check(long long x)
{
    int cnt = 1;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!sum)
            sum = a[i];
        else if (sum + d + a[i] <= x)
            sum += d + a[i];
        else
        {
            cnt++;
            sum = a[i];
        }
    }
    return cnt <= k;
}
int main()
{
    cin >> n >> k >> d;
    long long l = 0, r = 1LL * (n - 1) * d;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        l = max(l, 1LL * a[i]);
        r += a[i];
    }
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
