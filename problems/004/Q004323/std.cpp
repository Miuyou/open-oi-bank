#include <bits/stdc++.h>
using namespace std;
const int M = 1 << 20;
int a[200010];
bool ok[M], flip[M];
int main()
{
    int n, b;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    ok[0] = true;
    for (int j = 0; j < b; ++j)
    {
        int m = 1 << j, v = 0;
        fill(flip, flip + m, false);
        for (int i = 1; i <= n; ++i)
        {
            v ^= a[i] >> j & 1;
            int t = m - a[i] % m;
            if (t < m)
                flip[t] = !flip[t];
        }
        for (int i = 0; i < m; ++i)
        {
            v ^= flip[i];
            ok[i + m] = ok[i] = ok[i] && !v;
        }
    }
    int cnt = 0, id = -1;
    for (int i = 0; i < (1 << b); ++i)
        if (ok[i])
        {
            if (id < 0)
                id = i;
            ++cnt;
        }
    cout << cnt << " " << id;
}
