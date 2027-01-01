#include <bits/stdc++.h>
using namespace std;
int mod;
vector<int> row(int n)
{
    vector<int> a(n + 1);
    a[0] = 1 % mod;
    for (int i = 1; i <= n; ++i)
        for (int j = i; j >= 1; --j)
            a[j] = (a[j] + a[j - 1]) % mod;
    return a;
}
int main()
{
    int n, a, b, q;
    cin >> n >> a >> b >> mod >> q;
    auto x = row(a), y = row(n - a);
    long long first = row(n)[a];
    vector<int> s(n + 2);
    for (int i = 0; i <= n; ++i)
    {
        long long w = 0;
        if (i <= a && i <= b && b - i <= n - a)
            w = first * x[i] % mod * y[b - i] % mod;
        s[i + 1] = (s[i] + w) % mod;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%d\n", (s[r + 1] - s[l] + mod) % mod);
    }
}
