#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
const long long inf = 1LL << 60;
int x[N], c[N];
long long f[N];
int main()
{
    int n, l = 1, r = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int m;
        cin >> m;
        for (int j = r + 1; j <= r + m; ++j)
        {
            cin >> x[j] >> c[j];
            f[j] = i == 1 ? c[j] : inf;
        }
        if (i > 1)
        {
            int p = l;
            long long z = inf;
            for (int j = r + 1; j <= r + m; ++j)
            {
                while (p <= r && x[p] <= x[j])
                {
                    z = min(z, f[p] - x[p]);
                    ++p;
                }
                if (z < inf)
                    f[j] = z + x[j] + c[j];
            }
            p = r;
            z = inf;
            for (int j = r + m; j > r; --j)
            {
                while (p >= l && x[p] >= x[j])
                {
                    z = min(z, f[p] + x[p]);
                    --p;
                }
                if (z < inf)
                    f[j] = min(f[j], z - x[j] + c[j]);
            }
        }
        l = r + 1;
        r += m;
    }
    cout << *min_element(f + l, f + r + 1);
}
