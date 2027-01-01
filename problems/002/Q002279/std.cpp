#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], u[N], v[N];
long long f[N];
int main()
{
    int n;
    cin >> n >> f[n + 1];
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> u[i] >> b[i] >> v[i];
    for (int i = n; i >= 1; --i)
    {
        long long x = max(1LL * a[i], f[i + 1] - u[i]);
        long long y = max(1LL * b[i], f[i + 1] - v[i]);
        f[i] = min(x, y);
    }
    cout << f[1];
}
