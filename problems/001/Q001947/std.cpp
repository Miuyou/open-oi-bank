#include <bits/stdc++.h>
using namespace std;
int e[45];
int main()
{
    long long n, ans = 1;
    cin >> n;
    int tot = 0;
    for (long long p = 2; p <= n / p; ++p)
    {
        if (n % p)
            continue;
        ans *= p;
        ++tot;
        while (n % p == 0)
        {
            n /= p;
            ++e[tot];
        }
    }
    if (n > 1)
    {
        ans *= n;
        e[++tot] = 1;
    }
    int t = 0;
    for (int i = 1; i <= tot; ++i)
        while ((1 << t) < e[i])
            ++t;
    bool extra = false;
    for (int i = 1; i <= tot; ++i)
        if (e[i] != (1 << t))
            extra = true;
    cout << ans << ' ' << t + extra;
}
