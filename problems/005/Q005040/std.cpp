#include <bits/stdc++.h>
using namespace std;
int a[200010], d[200010];
int main()
{
    int n, q, p = 1;
    cin >> n >> q;
    for (int i = 1; i < n; ++i)
        cin >> a[i];
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        if (x > y)
            swap(x, y);
        ++d[x];
        --d[y];
    }
    long long ans = 0;
    for (int i = 1; i < n; ++i)
    {
        d[i] += d[i - 1];
        ans += 1LL * d[i] * a[i];
        if (d[i] > d[p])
            p = i;
    }
    cout << ans << " " << p;
}
