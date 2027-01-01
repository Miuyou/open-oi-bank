#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, k, a[N], u[N], b[N], v[N];
long long d[N];
bool check(long long x)
{
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        s += a[i] - x * u[i];
        d[i] = b[i] - x * v[i] - (a[i] - x * u[i]);
    }
    sort(d + 1, d + n + 1, greater<long long>());
    for (int i = 1; i <= k; ++i)
        s += d[i];
    return s >= 0;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> u[i] >> b[i] >> v[i];
    int l = 0, r = 1000001;
    while (r - l > 1)
    {
        int m = (l + r) / 2;
        if (check(m))
            l = m;
        else
            r = m;
    }
    cout << l << "\n";
}
