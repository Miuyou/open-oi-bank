#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[10010][55];
int main()
{
    int n, k, m, a[10010];
    cin >> n >> k >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 0; i <= n; ++i)
        fill(f[i], f[i] + k + 1, inf);
    f[0][0] = 0;
    for (int i = 0; i < n; ++i)
    {
        long long x = 0;
        for (int j = i + 1; j <= n && j <= i + k + 1; ++j)
        {
            if (j > i + 1 && x < a[j])
                break;
            x += a[j];
            int t = j - i - 1;
            for (int c = 0; c + t <= k; ++c)
                if (f[i][c] != inf)
                    f[j][c + t] = min(f[j][c + t], f[i][c] + (x - m) * (x - m));
        }
    }
    cout << *min_element(f[n], f[n] + k + 1);
}
