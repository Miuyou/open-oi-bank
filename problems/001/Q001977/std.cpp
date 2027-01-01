#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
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
int a[N], b[N];
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int n;
        scanf("%d", &n);
        sieve(n);
        fill(a + 1, a + n + 1, 0);
        int cnt = n;
        for (int p = n / 2; p >= 2; --p)
        {
            if (bad[p])
                continue;
            int t = 0;
            for (int x = p; x <= n; x += p)
                if (!a[x])
                    b[++t] = x;
            for (int i = 1; i <= t; ++i)
                a[b[i]] = b[i % t + 1];
            cnt -= t;
        }
        printf("%d", cnt);
        for (int i = 1; i <= n; ++i)
            printf(" %d", a[i] ? a[i] : i);
        puts("");
    }
}
