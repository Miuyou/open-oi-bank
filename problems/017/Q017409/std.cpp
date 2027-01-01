#include <bits/stdc++.h>
using namespace std;
const int N = 21;
int a[N], b[N], c[N], d[N];
long long f[1 << 20];
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> c[i] >> b[i] >> d[i];
    for (int x = 1; x <= s; ++x)
    {
        f[x] = 1LL << 60;
        for (int i = 1; i <= n; ++i)
        {
            int w = 1 << (i - 1);
            if (!(x & w))
                continue;
            int y = x - w;
            f[x] = min(f[x], f[y ^ a[i]] + c[i]);
            f[x] = min(f[x], f[y ^ b[i]] + d[i]);
        }
    }
    cout << f[s];
}
