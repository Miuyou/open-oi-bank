#include <bits/stdc++.h>
using namespace std;
long long f[100010];
int main()
{
    int n, q, v = 0;
    cin >> n >> q;
    memset(f, 0x3f, sizeof f);
    f[0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        long long c;
        cin >> d >> c;
        v += d;
        for (int j = v; j >= d; --j)
            f[j] = min(f[j], f[j - d] + c);
    }
    for (int j = v - 1; j >= 0; --j)
        f[j] = min(f[j], f[j + 1]);
    while (q--)
    {
        int x;
        cin >> x;
        if (x > v)
            cout << -1 << "\n";
        else
            cout << f[x] << "\n";
    }
}
