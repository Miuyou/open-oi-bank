#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int s[N], zero[N], nine[N];
int main()
{
    int n, q;
    string a, b;
    cin >> n >> q >> a >> b;
    for (int i = n; i >= 1; --i)
    {
        s[i] += a[i - 1] + b[i - 1] - 2 * '0';
        s[i - 1] = s[i] / 10;
        s[i] %= 10;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == 0)
            zero[i] = zero[i - 1] + 1;
        if (s[i] == 9)
            nine[i] = nine[i - 1] + 1;
    }
    while (q--)
    {
        int p, d;
        scanf("%d%d", &p, &d);
        int delta = d - (a[p - 1] - '0'), x = s[p] + delta;
        int ans = delta != 0;
        if (x < 0)
            ans += zero[p - 1] + 1;
        if (x >= 10)
            ans += nine[p - 1] + 1;
        printf("%d\n", ans);
    }
}
