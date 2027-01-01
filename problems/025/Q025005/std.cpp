#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
char a[N];

int main()
{
    int n, q, ans = 0;
    cin >> n >> q >> (a + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == '.')
            a[i] = 0;
    }
    a[n + 1] = 0;
    while (q--)
    {
        int p, d;
        cin >> p >> d;
        int t = strlen(a + p) + 1;
        if (p + t - 1 > n || d + t - 1 > n)
            continue;
        memmove(a + d, a + p, t);
        ++ans;
    }
    cout << ans << '\n';
    for (int i = 1; i <= n; ++i)
        cout << (a[i] ? a[i] : '.');
}
