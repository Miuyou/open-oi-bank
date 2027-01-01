#include <bits/stdc++.h>
using namespace std;
int n, k, a[200010];
bool check(long long d)
{
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
        sum += min(d, 1LL * a[i]);
    return sum >= k * d;
}
int main()
{
    cin >> n >> k;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        s += a[i];
    }
    long long l = 0, r = s / k;
    while (l < r)
    {
        long long mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
