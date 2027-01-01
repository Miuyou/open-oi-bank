#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], p[N];
int main()
{
    int n, h = 0, s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        h = max(h, a[i]);
    }
    for (int i = 2; i <= h; ++i)
        if (!p[i])
            for (int j = i; j <= h; j += i)
                if (!p[j])
                    p[j] = i;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int d = p[x], k = 0;
            while (x % d == 0)
                x /= d, ++k;
            s ^= k;
        }
    }
    int ans = 0, id = 0, v = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int d = p[x], k = 0;
            while (x % d == 0)
                x /= d, ++k;
            int t = k ^ s;
            if (t >= k)
                continue;
            int y = a[i];
            for (int j = t; j < k; ++j)
                y /= d;
            ++ans;
            if (!id || y < v)
                id = i, v = y;
        }
    }
    cout << ans << " " << id << " " << v;
}
