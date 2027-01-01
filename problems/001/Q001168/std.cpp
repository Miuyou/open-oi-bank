#include <bits/stdc++.h>
using namespace std;
int m[200005];
long long a[200005];

int main()
{
    int n, s = 0;
    long long t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> m[i];
        s += m[i];
        for (int j = 1; j <= m[i]; ++j)
        {
            int x;
            cin >> x;
            a[i] += x;
        }
        t += a[i];
    }
    int pos = 1, cnt = 1;
    for (int i = 2; i <= n; ++i)
    {
        long long x = (t - a[i]) * (s - m[pos]), y = (t - a[pos]) * (s - m[i]);
        if (x > y)
        {
            pos = i;
            cnt = 1;
        }
        else if (x == y)
            ++cnt;
    }
    cout << pos << ' ' << cnt;
}
