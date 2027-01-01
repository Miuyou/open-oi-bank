#include <bits/stdc++.h>
using namespace std;
long long f[20];
int main()
{
    int n;
    cin >> n;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        long long m, l, r;
        cin >> m >> l >> r;
        long long c = (r - l + m) % m + 1;
        for (int j = i; j; --j)
            f[j] = f[j] * (m - c) + f[j - 1] * c;
        f[0] *= m - c;
    }
    for (int j = 0; j <= n; ++j)
        cout << f[j] << (j == n ? '\n' : ' ');
}
