#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], tag[N], f[N], ver[N], now = 1;
void touch(int x)
{
    if (ver[x] != now)
    {
        ver[x] = now;
        f[x] = 0;
    }
}
int main()
{
    int n, q, base = 1;
    cin >> n >> q;
    ver[1] = now;
    f[1] = n;
    long long ans = 0;
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 2)
        {
            cin >> base;
            ++now;
            ver[base] = now;
            f[base] = n;
            ans = 0;
        }
        else
        {
            int i, y;
            cin >> i >> y;
            int x = tag[i] == now ? a[i] : base;
            if (x != y)
            {
                touch(x);
                touch(y);
                ans += f[x] - 1 - f[y];
                --f[x];
                ++f[y];
                tag[i] = now;
                a[i] = y;
            }
        }
        cout << ans << "\n";
    }
}
