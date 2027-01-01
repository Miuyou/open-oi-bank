#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, last, cnt = 0;
    long long sum = 0;
    cin >> n >> m >> last;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int d = x - last;
        if (d < 0)
        {
            d += m;
            ++cnt;
        }
        sum += d;
        last = x;
    }
    cout << sum << ' ' << cnt;
}
