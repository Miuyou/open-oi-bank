#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
int a[N], s[N], f[N][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s[i] = s[i - 1] + a[i];
    }
    for (int l = n; l >= 1; --l)
    {
        f[l][l] = a[l];
        for (int r = l + 1; r <= n; ++r)
        {
            f[l][r] = max(f[l + 1][r], f[l][r - 1]);
            if ((r - l) % 2 == 0)
                f[l][r] = max(f[l][r], s[r] - s[l - 1] - abs(a[r] - a[l]));
        }
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        cout << f[l][r] << '\n';
    }
}
