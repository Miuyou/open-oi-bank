#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, t = 0;
    string a, b;
    cin >> n >> a >> b;
    for (int i = n - 1; i >= 0; --i)
    {
        int x = b[i] - a[i] - t;
        t = x < 0;
        if (t)
            x += 10;
        b[i] = '0' + x;
    }
    cout << b;
}
