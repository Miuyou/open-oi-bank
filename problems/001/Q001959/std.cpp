#include <bits/stdc++.h>
using namespace std;
const int N = 10000000 + 10;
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
int p[N];
int main()
{
    int n;
    cin >> n;
    sieve(n);
    int tot = 0;
    for (int i = 2; i <= n; ++i)
        if (!bad[i])
            p[++tot] = i;
    int ans = 0, j = tot;
    for (int i = 1; i <= tot && 1LL * p[i] * p[i] <= n; ++i)
    {
        while (1LL * p[i] * p[j] > n)
            --j;
        ans += j - i + 1;
    }
    cout << ans;
}
