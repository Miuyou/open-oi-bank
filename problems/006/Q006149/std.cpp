#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int p[20], k;
int get(int i, int x)
{
    if (i == k || !x)
        return x;
    return get(i + 1, x) - get(i + 1, x / p[i]);
}
int main()
{
    int n, m, a;
    cin >> n >> m >> a;
    long long ans = 1;
    for (int i = 2, b; i <= n; ++i)
    {
        cin >> b;
        if (a % b)
        {
            cout << 0;
            return 0;
        }
        int t = a / b;
        k = 0;
        for (int j = 2; j * j <= t; ++j)
            if (t % j == 0)
            {
                p[k++] = j;
                while (t % j == 0)
                    t /= j;
            }
        if (t > 1)
            p[k++] = t;
        ans = ans * get(0, m / b) % mod;
        a = b;
    }
    cout << ans;
}
