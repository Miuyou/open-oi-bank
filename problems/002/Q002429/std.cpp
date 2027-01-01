#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long x, err = 0;
    cin >> n >> x;
    while (n--)
    {
        int k, h, e;
        cin >> k >> h >> e;
        x = x / k + h;
        err += e;
    }
    cout << x << ' ' << err;
}
