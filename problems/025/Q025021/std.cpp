#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int D = 1 << 20;
int n, c, a[N], b[N];

bool check(long long p, long long q)
{
    long long sum = 0, lim = c * q * q;
    for (int i = 1; i <= n; ++i)
    {
        long long x = a[i] * p - b[i] * q;
        if (x > 0)
            sum += x * x;
        if (sum >= lim)
            return 1;
    }
    return 0;
}

int main()
{
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    if (!check(1, 1))
    {
        cout << -1;
        return 0;
    }
    int l = 0, r = D;
    while (l + 1 < r)
    {
        int mid = (l + r) / 2;
        if (check(mid, D))
            r = mid;
        else
            l = mid;
    }
    int ans = 0, cnt = 0, k = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (b[i] * D <= a[i] * l)
            ++ans;
        else if (b[i] * D < a[i] * r)
            ++cnt, k = i;
    }
    if (k && !check(b[k], a[k]))
        ans += cnt;
    cout << ans;
}
