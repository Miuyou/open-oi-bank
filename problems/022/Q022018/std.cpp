#include <bits/stdc++.h>
using namespace std;
const int N = 360;
int a[N], c[N], last[N];
long long s[N], f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        s[i] = s[i - 1] + w;
    }
    for (int i = 1; i < n; ++i)
        cin >> c[i];
    for (int i = n; i; --i)
        last[i] = (a[i] == a[i + 1] ? last[i + 1] : i);
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            if (last[l] >= r)
                continue;
            f[l][r] = LLONG_MAX;
            for (int j = l; j < r; ++j)
            {
                long long v = c[j] * (s[r] - s[l - 1]) + f[l][j] + f[j + 1][r];
                f[l][r] = min(f[l][r], v);
            }
        }
    }
    cout << f[1][n];
}
