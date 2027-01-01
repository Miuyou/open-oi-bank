#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int n, x[N], w[N], tr[3][N];
void add(int i, int a, long long b)
{
    for (int k = 0; k < 3; ++k)
    {
        for (int j = i; j <= n; j += j & -j)
            tr[k][j] = (tr[k][j] + b) % mod;
        b = b * a % mod;
    }
}
int get(int k, int i)
{
    int s = 0;
    for (; i; i -= i & -i)
        s = (s + tr[k][i]) % mod;
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> w[i];
        add(i, x[i], w[i]);
    }
    while (q--)
    {
        int op, i;
        cin >> op >> i;
        if (op == 1)
        {
            add(i, x[i], -w[i]);
            cin >> x[i] >> w[i];
            add(i, x[i], w[i]);
        }
        else
        {
            int r;
            cin >> r;
            long long s[3];
            for (int k = 0; k < 3; ++k)
                s[k] = (get(k, r) - get(k, i - 1)) % mod;
            long long z = s[0] * s[2] - s[1] * s[1];
            cout << (z % mod + mod) % mod << "\n";
        }
    }
}
