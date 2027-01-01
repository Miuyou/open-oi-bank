#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 5, mod = 1000000007;
int p[N], f[N];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    p[0] = f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        long long sum = 0;
        for (int k = 1;; ++k)
        {
            int x = k * (3 * k - 1) / 2, y = x + k;
            if (x > i)
                break;
            int v = p[i - x];
            if (y <= i)
                v += p[i - y];
            if (k % 2)
                sum += v;
            else
                sum -= v;
        }
        p[i] = int((sum % mod + mod) % mod);
        sum = p[i];
        if (i >= a)
            sum -= p[i - a];
        if (i >= b)
            sum -= p[i - b];
        if (i >= a + b)
            sum += p[i - a - b] + f[i - a - b];
        f[i] = int((sum % mod + mod) % mod);
    }
    for (int i = 0; i <= n; ++i)
        cout << p[i] << " " << f[i] << "\n";
}
