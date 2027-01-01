#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int p[N], f[N], tot;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!f[i])
        {
            f[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= f[i] && i <= n / p[j]; ++j)
            f[i * p[j]] = p[j];
    }
}
int d[N], c[N];
long long s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    d[1] = s[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        int x = i / f[i];
        if (f[x] == f[i])
        {
            c[i] = c[x] + 1;
            d[i] = d[x] / (c[x] + 1) * (c[i] + 1);
        }
        else
        {
            c[i] = 1;
            d[i] = d[x] * 2;
        }
        s[i] = s[i - 1] + 1LL * i * d[i];
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        cout << s[r] - s[l - 1] << "\n";
    }
}
