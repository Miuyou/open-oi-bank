#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    int s = m;
    long long miss = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        s += min(a, m - s);
        int x = min(s, b);
        miss += b - x;
        s -= x;
    }
    cout << miss << ' ' << s;
}
