#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20;
int a[21], k[21], cnt[N];
bool f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r >> k[i];
        a[i] = (1 << r) - (1 << (l - 1));
    }
    for (int s = 1; s < (1 << n); ++s)
        cnt[s] = cnt[s >> 1] + (s & 1);
    for (int s = (1 << n) - 1; s >= 0; --s)
    {
        for (int i = 1; i <= n; ++i)
        {
            int w = 1 << (i - 1);
            if ((s & w) || cnt[s & a[i]] != k[i])
                continue;
            if (!f[s | w])
            {
                f[s] = 1;
                break;
            }
        }
    }
    cout << (f[0] ? 1 : 2);
}
