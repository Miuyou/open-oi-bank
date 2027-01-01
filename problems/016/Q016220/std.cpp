#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], k, ans;
map<int, array<int, 2>> f;
void change(int i, int d)
{
    int x = b[i] ? k - a[i] : a[i];
    auto &c = f[x];
    ans -= min(c[0], c[1]);
    c[b[i]] += d;
    ans += min(c[0], c[1]);
}
int main()
{
    int n, q;
    cin >> n >> q >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i];
        change(i, 1);
    }
    while (q--)
    {
        int i;
        cin >> i;
        change(i, -1);
        b[i] ^= 1;
        change(i, 1);
        cout << ans << "\n";
    }
}
