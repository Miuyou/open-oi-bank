#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int a[5005], f[5005];
int main()
{
    int q, k;
    cin >> q >> k;
    f[0] = 1;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        int x;
        cin >> op >> x;
        if (op == '+')
        {
            a[i] = x;
            for (int j = x; j <= k; ++j)
                f[j] = (f[j] + f[j - x]) % mod;
        }
        else
        {
            int w = a[x];
            for (int j = k; j >= w; --j)
                f[j] = (f[j] - f[j - w] + mod) % mod;
        }
        cout << f[k] << "\n";
    }
}
