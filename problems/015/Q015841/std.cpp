#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], p[N], s[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = gcd(p[i - 1], a[i]);
    }
    for (int i = n; i >= 1; --i)
        s[i] = gcd(s[i + 1], a[i]);
    int best = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        int g = gcd(p[i - 1], s[i + 1]);
        for (int y : {a[i] - 1, a[i] + 1})
        {
            if (!y)
                continue;
            int d = gcd(g, y);
            if (d > best)
                best = d, cnt = 1;
            else if (d == best)
                ++cnt;
        }
    }
    cout << best << " " << cnt;
}
