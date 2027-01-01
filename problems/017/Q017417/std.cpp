#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], c[N], d[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> c[i] >> d[i];
    for (int i = n; i >= 1; --i)
    {
        f[i] = a[i] - f[i + 1];
        if (d[i])
            f[i] = max(f[i], a[i] - 2LL * c[i] - f[i + d[i] + 1]);
    }
    cout << f[1];
}
