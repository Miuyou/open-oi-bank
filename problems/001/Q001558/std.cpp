#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int n, k, a[N], b[N], c[N];
bool check(long long t)
{
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long p = 1LL * a[i] * b[i] + c[i];
        sum += t / p * b[i] + min(t % p / a[i], 1LL * b[i]);
        if (sum >= k)
            return 1;
    }
    return 0;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &a[i], &b[i], &c[i]);
    long long l = 0, r = 1LL * k * (a[1] + c[1]);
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
