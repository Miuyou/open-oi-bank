#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        long long a, m, c;
        cin >> a >> m >> c;
        if (a > t)
        {
            cout << i << " 0";
            return 0;
        }
        t -= a;
        if (c > 0 && m > t / c)
        {
            cout << i << ' ' << t / c + 1;
            return 0;
        }
        t -= m * c;
    }
    cout << "0 0";
}
