#include <bits/stdc++.h>
using namespace std;
int p[21], f[1 << 21];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        string a;
        cin >> a;
        for (int j = 0; j < n; ++j)
            if (a[j] == '1')
                p[j] |= 1 << i;
    }
    int ans = 0;
    for (int s = 1; s < (1 << n); ++s)
    {
        int h = __builtin_ctz(s);
        if (s == (1 << h))
        {
            f[s] = s;
            continue;
        }
        for (int j = h + 1; j < n; ++j)
            if (s >> j & 1)
            {
                if (f[s ^ (1 << j)] & p[j])
                    f[s] |= 1 << j;
            }
        if (f[s] & p[h])
            ++ans;
    }
    cout << ans;
}
