#include <bits/stdc++.h>
using namespace std;
long long f[50005];
int main()
{
    int n;
    long long a, b, c;
    cin >> n >> a >> b >> c;
    if (n % 2 == 0)
    {
        cout << -1 << '\n';
        return 0;
    }
    f[1] = c;
    for (int x = 3; x <= n; x += 2)
    {
        f[x] = f[x - 2] + a;
        for (int d = 3; d * d <= x; d += 2)
        {
            if (x % d == 0)
                f[x] = min(f[x], f[d] + f[x / d] + b);
        }
    }
    cout << f[n] << '\n';
}
