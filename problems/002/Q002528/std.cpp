#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m, s = 0;
    cin >> n >> m;
    int cnt = 0;
    while (s < n)
    {
        s += min({s + 1, m, n - s});
        cnt++;
    }
    cout << cnt << "\n";
    s = 0;
    while (s < n)
    {
        long long x = min({s + 1, m, n - s});
        s += x;
        cout << x << (s == n ? '\n' : ' ');
    }
}
