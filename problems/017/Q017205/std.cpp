#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], a[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int x = n; x >= 1; --x)
    {
        f[x] += a[x];
        int y = p[x];
        if (f[x] > f[y])
            swap(f[x], f[y]);
        ans += f[x] * f[x];
    }
    cout << ans + f[0] * f[0];
}
