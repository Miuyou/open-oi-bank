#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], f[N];
int main()
{
    int n, ans = 0, c = 0, g = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = gcd(f[i - 1], a[i]);
    }
    for (int i = n; i; --i)
    {
        int x = gcd(g, f[i - 1]);
        if (x > ans)
        {
            ans = x;
            c = 0;
        }
        c += x == ans;
        g = gcd(g, a[i]);
    }
    cout << ans << " " << c;
}
