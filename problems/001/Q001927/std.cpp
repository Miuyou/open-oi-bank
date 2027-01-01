#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
struct Term
{
    int b;
    long long c;
} a[N];
bool cmp(Term u, Term v)
{
    return u.b < v.b;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long c;
        int x, b = 1;
        cin >> c >> x;
        if (!x)
            c = 0;
        for (int p = 2; p <= x / p; ++p)
        {
            if (x % p)
                continue;
            while (x % (p * p) == 0)
            {
                x /= p * p;
                c *= p;
            }
            if (x % p == 0)
            {
                x /= p;
                b *= p;
            }
        }
        a[i] = {b * max(1, x), c};
    }
    sort(a + 1, a + n + 1, cmp);
    int k = 0;
    for (int i = 1, j; i <= n; i = j)
    {
        j = i;
        long long c = 0;
        while (j <= n && a[j].b == a[i].b)
            c += a[j++].c;
        if (c)
            a[++k] = {a[i].b, c};
    }
    cout << k << '\n';
    for (int i = 1; i <= k; ++i)
        cout << a[i].b << ' ' << a[i].c << '\n';
}
