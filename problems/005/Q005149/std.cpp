#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], cnt[N * 4];
long long s[N * 4][3];
void add(int p, int l, int r, int x, int d)
{
    cnt[p] += d;
    if (l == r)
    {
        for (int i = 0; i < 3; ++i)
            s[p][i] = 1LL * x * ((cnt[p] + 2 - i) / 3);
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        add(p * 2, l, m, x, d);
    else
        add(p * 2 + 1, m + 1, r, x, d);
    int k = cnt[p * 2 + 1] % 3;
    for (int i = 0; i < 3; ++i)
        s[p][i] = s[p * 2 + 1][i] + s[p * 2][(i + 3 - k) % 3];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(1, 1, n, a[i], 1);
    }
    while (q--)
    {
        int p, x;
        cin >> p >> x;
        add(1, 1, n, a[p], -1);
        add(1, 1, n, x, 1);
        a[p] = x;
        cout << s[1][0] << ' ' << s[1][1] << ' ' << s[1][2] << '\n';
    }
}
