#include <bits/stdc++.h>
using namespace std;
const int N = 5000010;
int p[500010], d[N], a[1000010];
unsigned char e[N];
int main()
{
    int q, n = 1, c = 0;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> a[i];
        n = max(n, a[i]);
    }
    d[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (!d[i])
        {
            p[++c] = i;
            d[i] = 2;
            e[i] = 1;
        }
        for (int j = 1; j <= c && p[j] <= n / i; ++j)
        {
            int x = p[j] * i;
            if (i % p[j] == 0)
            {
                e[x] = e[i] + 1;
                d[x] = d[i] / (e[i] + 1) * (e[x] + 1);
                break;
            }
            d[x] = 2 * d[i];
            e[x] = 1;
        }
    }
    for (int i = 1; i <= q; ++i)
        cout << d[a[i]] << (i == q ? '\n' : ' ');
}
