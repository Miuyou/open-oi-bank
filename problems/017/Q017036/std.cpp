#include <bits/stdc++.h>
using namespace std;
int a[6010];
long long f[6010];
int main()
{
    int n, t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    fill(f + 1, f + n + 1, 1LL << 60);
    for (int l = 1; l <= n; ++l)
    {
        long long s = a[l];
        for (int r = l; r <= n; ++r)
        {
            if (r > l)
            {
                if (s < a[r])
                    break;
                s += a[r];
            }
            f[r] = min(f[r], f[l - 1] + abs(s - t));
        }
    }
    cout << f[n];
}
