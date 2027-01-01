#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int p[N], tot;
int main()
{
    int n, q;
    cin >> n >> q;
    sieve(n);
    for (int i = 2; i <= n; ++i)
        if (!bad[i])
            p[++tot] = i;
    while (q--)
    {
        int x;
        cin >> x;
        int cnt = 0, a = 0, b = 0;
        for (int i = 1; i <= tot && 2 * p[i] <= x; ++i)
        {
            if (bad[x - p[i]])
                continue;
            ++cnt;
            a = p[i];
            b = x - a;
        }
        cout << cnt << ' ' << a << ' ' << b << '\n';
    }
}
