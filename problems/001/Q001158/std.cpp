#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, t, b, cnt = 0;
    long long sum = 0;
    cin >> n >> t >> b;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int d = abs(x - t);
        if (d <= b)
        {
            ++cnt;
            sum += d;
        }
    }
    cout << cnt << ' ' << sum;
}
