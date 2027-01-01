#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, k, l[N], r[N], w[N], p[N], cnt[N];
long long f[N];
bool check(long long c)
{
    for (int i = 1; i <= n; ++i)
    {
        long long x = f[p[i]] + w[i] - c;
        int y = cnt[p[i]] + 1;
        f[i] = f[i - 1];
        cnt[i] = cnt[i - 1];
        if (x > f[i] || (x == f[i] && y > cnt[i]))
        {
            f[i] = x;
            cnt[i] = y;
        }
    }
    return cnt[n] >= k;
}
int main()
{
    cin >> n >> k;
    int j = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i] >> w[i];
        while (j + 1 < i && r[j + 1] < l[i])
            ++j;
        p[i] = j;
    }
    long long b = 1000000LL * n + 1, a = -b;
    if (!check(a))
    {
        cout << -1;
        return 0;
    }
    while (a < b)
    {
        long long mid = a + (b - a + 1) / 2;
        if (check(mid))
            a = mid;
        else
            b = mid - 1;
    }
    check(a);
    cout << f[n] + a * k;
}
