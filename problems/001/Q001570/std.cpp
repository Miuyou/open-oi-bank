#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, l[N], r[N], w[N];
long long a[N], d[N];
int bad(int t)
{
    fill(d + 1, d + n + 2, 0);
    for (int i = 1; i <= t; ++i)
    {
        d[l[i]] += w[i];
        d[r[i] + 1] -= w[i];
    }
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        sum += d[i];
        if (sum > a[i])
            return i;
    }
    return 0;
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d%d%d", &l[i], &r[i], &w[i]);
    int x = 1, y = m + 1;
    while (x < y)
    {
        int mid = (x + y) / 2;
        if (bad(mid))
            y = mid;
        else
            x = mid + 1;
    }
    if (x > m)
        cout << "0 0";
    else
        cout << x << " " << bad(x);
}
