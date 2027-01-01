#include <bits/stdc++.h>
using namespace std;
int a[200010], cnt;
long long rem;
void take(int n, int m, int odd)
{
    for (int i = m; i; --i)
    {
        int d = min(rem, 1LL * (n - m));
        a[++cnt] = 2 * (i + d) - odd;
        rem -= d;
    }
}
int main()
{
    int n, k, r;
    long long s;
    cin >> n >> k >> r >> s;
    int b = k - r;
    s -= 1LL * r * r + 1LL * b * (b + 1);
    if (r > (n + 1) / 2 || b > n / 2 || s < 0 || s % 2)
    {
        cout << -1;
        return 0;
    }
    rem = s / 2;
    take((n + 1) / 2, r, 1);
    take(n / 2, b, 0);
    if (rem)
        cout << -1;
    else
        for (int i = 1; i <= k; ++i)
            printf("%d%c", a[i], i == k ? '\n' : ' ');
}
