#include <bits/stdc++.h>
using namespace std;
const int N = 10010;
int n, m, k, a[N];
int check(int p, int q)
{
    long long x = 0, y = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (x <= y)
            x += 1LL * p * a[i];
        else
            y += 1LL * q * a[i];
        if (x == y)
            return i;
    }
    return 0;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int ans = 0;
    for (int p = 1; p <= m; ++p)
        for (int q = 1; q <= m; ++q)
            if (check(p, q) == k)
                ans++;
    cout << ans << "\n";
}
