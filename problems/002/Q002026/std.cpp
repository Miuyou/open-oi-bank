#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
pair<int, long long> a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        a[i] = {(x % m + m) % m, x};
    }
    sort(a + 1, a + n + 1);
    long long ans = 0;
    for (int i = 1; i <= n; i += 2)
    {
        if (a[i].first != a[i + 1].first)
        {
            cout << -1;
            return 0;
        }
        ans += (a[i + 1].second - a[i].second) / m;
    }
    cout << ans;
}
