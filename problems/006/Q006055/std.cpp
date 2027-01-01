#include <bits/stdc++.h>
using namespace std;
int v[1000010], s[1000010];
int main()
{
    int n, q, p;
    cin >> n >> q >> p;
    v[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            v[i] = p - 1LL * (p / i) * v[p % i] % p;
        s[i] = (s[i - 1] + v[i]) % p;
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        long long z = r - l + 1 - 1LL * (l - 1) * (s[r] - s[l - 1]);
        cout << (z % p + p) % p << '\n';
    }
}
