#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[210], v[210], b[N];
long long f[N];
int main()
{
    int n, q, m = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> p[i] >> v[i];
    for (int i = 1; i <= q; ++i)
    {
        cin >> b[i];
        m = max(m, b[i]);
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = p[i]; j <= m; ++j)
            f[j] = max(f[j], f[j - p[i]] + v[i]);
    }
    for (int i = 1; i <= q; ++i)
        cout << f[b[i]] << "\n";
}
