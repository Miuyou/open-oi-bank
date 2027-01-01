#include <bits/stdc++.h>
using namespace std;
int a[20];
int main()
{
    int n, q;
    cin >> n >> q;
    fill(a + 1, a + n + 1, -1);
    bool ok = 1;
    while (q--)
    {
        int i, d;
        cin >> i >> d;
        if (a[i] != -1 && a[i] != d)
            ok = 0;
        a[i] = d;
    }
    if (!ok || (a[1] == 0 && n > 1))
    {
        cout << "0 -1";
        return 0;
    }
    long long t = 1, x = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == -1)
        {
            a[i] = (i == 1 && n > 1);
            t *= 10 - a[i];
        }
        x = x * 10 + a[i];
    }
    cout << t << " " << x;
}
