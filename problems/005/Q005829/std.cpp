#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    if (*min_element(a + 1, a + n + 1) == *max_element(a + 1, a + n + 1))
    {
        cout << a[1];
        return 0;
    }
    long long t = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] % 2)
            a[i] += a[i] % 10;
        t = max(t, a[i]);
    }
    for (int i = 1; i <= n; ++i)
    {
        long long x = a[i];
        if (x % 10)
        {
            x += (t - x) / 20 * 20;
            while (x < t)
                x += x % 10;
        }
        if (x != t)
        {
            cout << -1;
            return 0;
        }
    }
    cout << t;
}
