#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, s = 0;
    int m, d = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        s += x;
        d = max(d, x);
    }
    cout << s + (n - 1) * d;
}
