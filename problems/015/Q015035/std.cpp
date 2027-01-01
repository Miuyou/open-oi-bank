#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, t = 0, best = 0, pos = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[++t];
        int c = 0;
        while (t >= 3 && a[t - 2] + a[t - 1] == a[t])
        {
            a[t - 2] = abs(a[t - 2] - a[t - 1]);
            t -= 2;
            ++c;
        }
        if (c > best)
        {
            best = c;
            pos = i;
        }
    }
    cout << best << " " << pos << "\n";
    for (int i = 1; i <= t; ++i)
        cout << a[i] << (i == t ? '\n' : ' ');
}
