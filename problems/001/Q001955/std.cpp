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
int s[N];
int main()
{
    int n, d, q;
    cin >> n >> d >> q;
    sieve(n);
    for (int i = 1; i <= n; ++i)
        s[i] = s[i - 1] + (i > d && !bad[i] && !bad[i - d]);
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%d\n", l + d > r ? 0 : s[r] - s[l + d - 1]);
    }
}
