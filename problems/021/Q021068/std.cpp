#include <bits/stdc++.h>
using namespace std;
const int N = 100010, D = 10, mod = 998244353;
int a[N][D], b[N][D], lo[N][D], hi[N][D], x[D], y[D], d;
long long countpos(int i)
{
    long long s = 1;
    for (int j = 0; j < d; ++j)
    {
        int l = max(x[j], lo[i][j]), r = min(y[j], hi[i][j]);
        if (l > r)
            return -1;
        s = s * (r - l + 1) % mod;
    }
    return s;
}
int main()
{
    int n;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < d; ++j)
            cin >> a[i][j] >> b[i][j];
    for (int j = 0; j < d; ++j)
    {
        x[j] = lo[n + 1][j] = -1000000000;
        y[j] = hi[n + 1][j] = 1000000000;
    }
    for (int i = n; i; --i)
    {
        for (int j = 0; j < d; ++j)
        {
            lo[i][j] = max(a[i][j], lo[i + 1][j]);
            hi[i][j] = min(b[i][j], hi[i + 1][j]);
        }
    }
    int ans = n, r = 1;
    long long num = 0;
    for (int l = 1; l <= n; ++l)
    {
        r = max(r, l);
        while (r <= n && countpos(r + 1) < 0)
            ++r;
        if (r > n)
            break;
        long long s = countpos(r + 1);
        if (r - l + 1 < ans)
        {
            ans = r - l + 1;
            num = s;
        }
        else if (r - l + 1 == ans)
            num = (num + s) % mod;
        for (int j = 0; j < d; ++j)
        {
            x[j] = max(x[j], a[l][j]);
            y[j] = min(y[j], b[l][j]);
        }
    }
    cout << ans << " " << num << "\n";
}
