#include <bits/stdc++.h>
using namespace std;
long long s[500010];
int main()
{
    int n;
    long long b;
    cin >> n >> b;
    long long l = 0, r = b, t = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &s[i]);
        if (i % 2)
        {
            l = max(l, -t);
            r = min(r, b - t);
        }
        else
        {
            l = max(l, t - b);
            r = min(r, t);
        }
        t = s[i] - t;
    }
    if (n % 2)
    {
        if (t % 2)
            r = -1;
        l = max(l, t / 2);
        r = min(r, t / 2);
    }
    else if (t)
        r = -1;
    if (l > r)
    {
        cout << "0\n";
        return 0;
    }
    cout << r - l + 1 << "\n";
    for (int i = 1; i <= n; ++i)
    {
        printf("%lld%c", l, i == n ? '\n' : ' ');
        l = s[i] - l;
    }
}
