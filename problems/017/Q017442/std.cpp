#include <bits/stdc++.h>
using namespace std;
const int N = 4010, mod = 998244353;
int l[N], r[N], c[N];
long long f[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        int a = 1, b = n + 1;
        while (a < b)
        {
            int mid = (a + b) / 2;
            if (x <= l[mid] && r[mid] <= y)
                b = mid;
            else
                a = mid + 1;
        }
        ++c[a];
    }
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        c[i] += c[i - 1];
        for (int j = min(k, c[i]); j >= 1; --j)
            f[j] = (f[j] + f[j - 1] * (c[i] - j + 1)) % mod;
    }
    cout << f[k];
}
