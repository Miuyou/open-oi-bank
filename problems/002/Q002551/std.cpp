#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N];
int main()
{
    int q, l = 0;
    cin >> q;
    int r = q + 1;
    long long x = 0, y = 0, u = 0, v = 0, ans = 0;
    while (q--)
    {
        char s;
        int w;
        cin >> s >> w;
        if (s == 'L')
        {
            if (w)
            {
                a[++l] = w;
                x += w;
            }
            else
                x -= a[l--];
        }
        else
        {
            if (w)
            {
                a[--r] = w;
                y += w;
            }
            else
                y -= a[r++];
        }
        u = max(u, x);
        v = max(v, y);
        ans = max(ans, x + y);
    }
    cout << ans << " " << u + v;
}
