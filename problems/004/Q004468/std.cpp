#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 18;
int a[N], b[N];
int last(int i, int r)
{
    int j = i + 1;
    while (j < r && a[j] == a[i])
        ++j;
    return j;
}
int main()
{
    int h;
    cin >> h;
    int n = 1 << h;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int d = 1; d < n; d *= 2)
    {
        int best = INT_MAX;
        long long cnt = 0;
        for (int l = 0; l < n; l += d * 2)
        {
            int m = l + d, r = m + d, i = l, j = m;
            int s = last(i, m), t = last(j, r);
            while (i < m && j < r)
            {
                int x = a[i], y = a[j], v = abs(x - y);
                if (v < best)
                {
                    best = v;
                    cnt = 0;
                }
                if (v == best)
                    cnt += 1LL * (s - i) * (t - j);
                if (x <= y)
                {
                    i = s;
                    if (i < m)
                        s = last(i, m);
                }
                if (x >= y)
                {
                    j = t;
                    if (j < r)
                        t = last(j, r);
                }
            }
            merge(a + l, a + m, a + m, a + r, b + l);
        }
        copy(b, b + n, a);
        cout << best << " " << cnt << "\n";
    }
}
