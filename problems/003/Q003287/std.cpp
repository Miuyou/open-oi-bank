#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int a[N];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i + n] = a[i];
    }
    int f = 1, g = 1, ans = 1, pos = 1;
    for (int i = 2; i <= 2 * n; ++i)
    {
        if (abs(a[i] - a[i - 1]) > d)
        {
            g = min(n, f + 1);
            f = 1;
        }
        else
        {
            f = min(n, f + 1);
            g = min(n, g + 1);
        }
        int l = (i - g) % n + 1;
        if (g > ans || (g == ans && l < pos))
        {
            ans = g;
            pos = l;
        }
    }
    cout << ans << " " << pos;
}
