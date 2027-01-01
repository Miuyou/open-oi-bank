#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
struct node
{
    long long a, b;
} p[N];
long long fac[N];
bool cmp(const node &x, const node &y)
{
    return (x.a - 1) * y.b < (y.a - 1) * x.b;
}
int main()
{
    int n;
    cin >> n;
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    int r = 0, c = 0, m = 0, h = 0;
    long long x = 0;
    bool pos = false;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        if (b)
            pos = true;
        if (!a)
        {
            ++r;
            if (b > x)
            {
                x = b;
                c = 1;
            }
            else if (b == x)
                ++c;
        }
        else if (a == 1 && b == 0)
            ++h;
        else
            p[++m] = {a, b};
    }
    if (!pos)
    {
        cout << 0 << " " << fac[n];
        return 0;
    }
    long long cnt = r ? c * fac[r - 1] % mod : 1;
    sort(p + 1, p + m + 1, cmp);
    for (int i = 1; i <= m;)
    {
        int j = i + 1;
        while (j <= m && !cmp(p[i], p[j]))
            ++j;
        cnt = cnt * fac[j - i] % mod;
        for (int k = i; k < j; ++k)
            x = (p[k].a * x + p[k].b) % mod;
        i = j;
    }
    for (int i = n - h + 1; i <= n; ++i)
        cnt = cnt * i % mod;
    cout << x % mod << " " << cnt;
}
