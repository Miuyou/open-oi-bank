#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const long long inf = 1LL << 60;
long long a[N], b[N], f[50010];
int v[N];
int main()
{
    int n, t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> v[i];
    fill(f + 1, f + t + 1, inf);
    for (int i = n; i >= 1; --i)
    {
        for (int j = t; j >= 1; --j)
        {
            int k = max(0, j - v[i]);
            if (f[k] != inf)
                f[j] = min(f[j], a[i] + max(0LL, f[k] - b[i]));
        }
    }
    if (f[t] == inf)
        cout << -1;
    else
        cout << f[t];
}
