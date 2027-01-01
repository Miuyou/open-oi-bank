#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
long long s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s[i] = s[i - 1] + a[i];
    }
    sort(a + 1, a + n + 1);
    long long t = 0;
    for (int i = 1; i <= n; ++i)
    {
        t += a[i];
        s[i] -= t;
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        printf("%lld\n", s[r] - s[l - 1]);
    }
}
