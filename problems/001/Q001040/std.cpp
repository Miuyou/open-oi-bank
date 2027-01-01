#include <bits/stdc++.h>
using namespace std;
int t[3005], a[3005];
long long f[3005];
int main()
{
    int n, c, h;
    cin >> n >> c >> h;
    for (int i = 1; i <= n; ++i)
    {
        cin >> t[i] >> a[i];
        if (a[i] > c)
        {
            cout << -1;
            return 0;
        }
        long long size = 0, w = 0;
        f[i] = f[i - 1] + h;
        for (int j = i; j >= 1; --j)
        {
            size += a[j];
            if (size > c)
                break;
            w += t[i] - t[j];
            f[i] = min(f[i], f[j - 1] + w + h);
        }
    }
    cout << f[n];
}
