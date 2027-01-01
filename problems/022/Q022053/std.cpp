#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
void answer(long long red, long long all)
{
    if (!all)
    {
        cout << "-1\n";
        return;
    }
    long long d = gcd(red, all);
    cout << red / d << " " << all / d << "\n";
}
long long d[2][N];
int main()
{
    int n, m, t, q;
    cin >> n >> m >> t >> q;
    while (n--)
    {
        int w, b, l, r, c;
        cin >> w >> b >> l >> r >> c;
        d[b][l] += 1LL * w * c;
        d[b][r + 1] -= 1LL * w * c;
    }
    for (int b = 0; b < 2; ++b)
    {
        for (int i = 1; i <= m; ++i)
            d[b][i] += d[b][i - 1];
    }
    while (q--)
    {
        int x;
        cin >> x;
        answer(d[1][x], d[0][x] + d[1][x]);
    }
}
