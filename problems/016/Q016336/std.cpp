#include <bits/stdc++.h>
using namespace std;
const int N = 100010, H = 20;
int a[N], cnt[H][N], s[H][N], nxt[H][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int h = 0; h < H; ++h)
    {
        int u = 1 << h;
        for (int i = 1; i <= n; ++i)
        {
            bool ok = a[i] < 2 * u;
            cnt[h][i] = cnt[h][i - 1] + ok;
            s[h][i] = s[h][i - 1] ^ (ok ? a[i] : 0);
        }
        nxt[h][n + 1] = n + 1;
        for (int i = n; i; --i)
        {
            if (a[i] >= u && a[i] < 2 * u)
                nxt[h][i] = i;
            else
                nxt[h][i] = nxt[h][i + 1];
        }
    }
    while (q--)
    {
        int l, r, x;
        cin >> l >> r >> x;
        int ans = 0;
        for (int h = H - 1; h >= 0 && l <= r; --h)
        {
            if (!(x >> h & 1))
                continue;
            int j = min(nxt[h][l], r);
            ans += cnt[h][j] - cnt[h][l - 1];
            x ^= s[h][j] ^ s[h][l - 1];
            l = j + 1;
        }
        cout << ans << " " << x << "\n";
    }
}
