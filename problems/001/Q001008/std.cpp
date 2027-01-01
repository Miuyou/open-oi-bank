#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long long s = 0, c = 0, p = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, z;
        cin >> x >> y >> z;
        s += x;
        c = max(s, c) + y;
        p = max(c, p) + z;
    }
    cout << p;
}
