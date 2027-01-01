#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 18;
const int mod = 1000000007;
char a[N], s[N];
int f[N][2];
void calc(int p)
{
    int l = p * 2, r = l + 1;
    long long x = f[l][0] + f[l][1], y = f[r][0] + f[r][1];
    for (int t = 0; t < 2; ++t)
    {
        if (s[p] == '?' || s[p] == 'A' + t)
            f[p][t] = (f[l][t] * y + f[r][t] * x) % mod;
        else
            f[p][t] = 0;
    }
}
int main()
{
    int h, q;
    cin >> h >> q >> (a + 1) >> (s + 1);
    int n = 1 << h;
    for (int i = 1; i <= n; ++i)
        f[n + i - 1][a[i] - 'A'] = 1;
    for (int i = n - 1; i; --i)
        calc(i);
    while (q--)
    {
        int p;
        cin >> p >> s[p];
        for (int i = p; i; i /= 2)
            calc(i);
        cout << (f[1][0] + f[1][1]) % mod << '\n';
    }
}
