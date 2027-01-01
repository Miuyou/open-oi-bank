#include <bits/stdc++.h>
using namespace std;
long long f[4010];
int main()
{
    int n, m;
    cin >> n >> m;
    while (n--)
    {
        int l, r, b;
        cin >> l >> r >> b;
        for (int x = 1; x <= m; ++x)
            f[x] = min(f[x], f[x - 1] + 1);
        for (int x = m - 1; x >= 0; --x)
            f[x] = min(f[x], f[x + 1] + 1);
        for (int x = 0; x <= m; ++x)
        {
            if (x < l || x > r)
                f[x] = 1LL << 60;
            else
                f[x] += (x - b) * (x - b);
        }
    }
    cout << *min_element(f, f + m + 1);
}
