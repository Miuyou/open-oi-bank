#include <bits/stdc++.h>
using namespace std;
const int N = 300010, mod = 998244353;
int f[N][4];
int main()
{
    int n, top = 0;
    cin >> n;
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        int t, c;
        cin >> t >> c;
        if (t == 1)
        {
            ++top;
            for (int j = 1; j <= 3; ++j)
                f[top][j] = !c || c == j;
            continue;
        }
        if (!top)
        {
            cout << 0;
            return 0;
        }
        int sum = 0;
        for (int j = 1; j <= 3; ++j)
        {
            if (c && c != j)
                f[top][j] = 0;
            sum = (sum + f[top][j]) % mod;
        }
        if (top == 1)
            ans = ans * sum % mod;
        else
        {
            for (int j = 1; j <= 3; ++j)
            {
                int v = (sum - f[top][j] + mod) % mod;
                f[top - 1][j] = 1LL * f[top - 1][j] * v % mod;
            }
        }
        --top;
    }
    cout << (top ? 0 : ans);
}
